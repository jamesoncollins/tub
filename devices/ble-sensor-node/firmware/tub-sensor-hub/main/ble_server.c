#include "hub_ble_server.h"
#include <string.h>
#include "esp_mac.h"
#include "esp_log.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "host/ble_sm.h"
#include "host/util/util.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

void ble_store_config_init(void);

#define DEVICE_NAME "Tub Hub"
#define PRIVATE_READ (BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_READ_ENC | BLE_GATT_CHR_F_READ_AUTHEN)
#define PRIVATE_WRITE (BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_WRITE_ENC | BLE_GATT_CHR_F_WRITE_AUTHEN)
#define UUID(id) BLE_UUID128_DECLARE(HUB_BLE_UUID_LE(id))

_Static_assert(HUB_BLE_BANK_BYTES <= BLE_ATT_ATTR_MAX_LEN, "GATT bank too long");
_Static_assert(CONFIG_BT_NIMBLE_MAX_CONNECTIONS == 1, "Caches are for a single connection");

static const char *TAG = "hub_ble";
static uint8_t address_type;
static uint32_t passkey;
static registers_t copy;

// Only the NimBLE host task accesses these buffers. Keep separate long-read
// images so an intervening read of a different characteristic is harmless.
static int access_value(uint16_t conn, uint16_t attr, struct ble_gatt_access_ctxt *ctx,
                        void *arg)
{
    hub_ble_value_t *value = arg;
    struct ble_gap_conn_desc desc;
    if (ble_gap_conn_find(conn, &desc) ||
        !hub_ble_authorized(value->id, desc.sec_state.encrypted, desc.sec_state.authenticated))
        return BLE_ATT_ERR_INSUFFICIENT_AUTHEN;
    if (ctx->op == BLE_GATT_ACCESS_OP_WRITE_CHR && value->id == HUB_BLE_WRITE) {
        uint8_t frame[HUB_BLE_MAX_WRITE];
        uint16_t size = OS_MBUF_PKTLEN(ctx->om);
        if (ctx->offset || size < 2 || size > sizeof(frame))
            return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;
        if (os_mbuf_copydata(ctx->om, 0, size, frame)) return BLE_ATT_ERR_UNLIKELY;
        return hub_ble_submit(frame, size) ? 0 : HUB_BLE_ATT_BUSY;
    }
    if (ctx->op != BLE_GATT_ACCESS_OP_READ_CHR || !value->bytes)
        return BLE_ATT_ERR_UNLIKELY;
    uint64_t now = 0;
    if (!ctx->offset) {
        value->length = 0;
        if (!hub_ble_copy(&copy, &now)) return HUB_BLE_ATT_BUSY;
    }
    if (!hub_ble_read(value, ctx->offset, &copy, now)) return BLE_ATT_ERR_INVALID_OFFSET;
    // ESP-IDF 5.5 NimBLE applies ctx->offset after this callback returns.
    return os_mbuf_append(ctx->om, value->bytes, value->length)
           ? BLE_ATT_ERR_INSUFFICIENT_RES : 0;
}

#define READ_CHR(key, permissions, size) \
    { .uuid = UUID(key), .flags = (permissions), .access_cb = access_value, \
      .arg = &(hub_ble_value_t){.id = (key), .bytes = (uint8_t[size]){0}} }

static const struct ble_gatt_chr_def monitor[] = {
    READ_CHR(HUB_BLE_STATUS, BLE_GATT_CHR_F_READ, HUB_BLOCK_BYTES),
    READ_CHR(HUB_BLE_TEMPERATURES, BLE_GATT_CHR_F_READ, HUB_NTC_COUNT * HUB_BLOCK_BYTES),
    READ_CHR(HUB_BLE_FLOWS, BLE_GATT_CHR_F_READ, HUB_FLOW_COUNT * HUB_BLOCK_BYTES),
    READ_CHR(HUB_BLE_ANALOG, BLE_GATT_CHR_F_READ, HUB_ADC_COUNT * HUB_BLOCK_BYTES),
    READ_CHR(HUB_BLE_ALL, BLE_GATT_CHR_F_READ, HUB_BLE_BANK_BYTES),
    {0}
};

static const struct ble_gatt_chr_def control[] = {
    READ_CHR(HUB_BLE_SETTINGS, PRIVATE_READ, HUB_BLE_SETTINGS_BYTES),
    READ_CHR(HUB_BLE_OUTPUTS, PRIVATE_READ, 1),
    { .uuid = UUID(HUB_BLE_WRITE), .flags = PRIVATE_WRITE,
      .arg = &(hub_ble_value_t){.id = HUB_BLE_WRITE}, .access_cb = access_value },
    READ_CHR(HUB_BLE_RESULT, PRIVATE_READ, HUB_BLOCK_BYTES),
    READ_CHR(HUB_BLE_SNAPSHOT, PRIVATE_READ, HUB_BLE_BANK_BYTES),
    {0}
};

static const struct ble_gatt_svc_def services[] = {
    { .type = BLE_GATT_SVC_TYPE_PRIMARY, .uuid = UUID(HUB_BLE_MONITOR),
      .characteristics = monitor },
    { .type = BLE_GATT_SVC_TYPE_PRIMARY, .uuid = UUID(HUB_BLE_CONTROL),
      .characteristics = control },
    {0}
};

static void end_session(void)
{
    for (const struct ble_gatt_svc_def *s = services; s->uuid; ++s) {
        for (const struct ble_gatt_chr_def *c = s->characteristics; c->uuid; ++c) {
            hub_ble_value_t *value = c->arg;
            value->length = 0;
        }
    }
    hub_ble_disconnected();
}

static void advertise(void);

static int gap_event(struct ble_gap_event *event, void *arg)
{
    switch (event->type) {
    case BLE_GAP_EVENT_CONNECT:
        if (event->connect.status) advertise();
        break;
    case BLE_GAP_EVENT_DISCONNECT:
        end_session();
        advertise();
        break;
    case BLE_GAP_EVENT_ADV_COMPLETE:
        advertise();
        break;
    case BLE_GAP_EVENT_REPEAT_PAIRING:
        // Never evict an existing bond just because a peer asked to re-pair.
        return BLE_GAP_REPEAT_PAIRING_IGNORE;
    case BLE_GAP_EVENT_PASSKEY_ACTION: {
        if (event->passkey.params.action != BLE_SM_IOACT_DISP)
            return BLE_HS_ENOTSUP;
        struct ble_sm_io input = {.action = BLE_SM_IOACT_DISP, .passkey = passkey};
        return ble_sm_inject_io(event->passkey.conn_handle, &input);
    }
    default:
        break;
    }
    return 0;
}

static void advertise(void)
{
    if (ble_gap_adv_active()) return;
    ble_uuid128_t uuid = BLE_UUID128_INIT(HUB_BLE_UUID_LE(HUB_BLE_MONITOR));
    struct ble_hs_adv_fields fields = {
        .flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP,
        .name = (uint8_t *)DEVICE_NAME, .name_len = sizeof(DEVICE_NAME) - 1,
        .name_is_complete = 1, .uuids128 = &uuid, .num_uuids128 = 1,
    };
    struct ble_gap_adv_params params = {
        .conn_mode = BLE_GAP_CONN_MODE_UND, .disc_mode = BLE_GAP_DISC_MODE_GEN,
    };
    int rc = ble_gap_adv_set_fields(&fields);
    if (!rc) rc = ble_gap_adv_start(address_type, NULL, BLE_HS_FOREVER, &params, gap_event, NULL);
    if (rc) ESP_LOGE(TAG, "Advertising failed: %d", rc);
}

static void synced(void)
{
    if (ble_hs_util_ensure_addr(0) || ble_hs_id_infer_auto(0, &address_type)) {
        ESP_LOGE(TAG, "No BLE address");
        return;
    }
    advertise();
}

static void reset(int reason)
{
    end_session();
}

static void host_task(void *context)
{
    nimble_port_run();
    nimble_port_freertos_deinit();
}

void hub_ble_start(void)
{
    uint8_t mac[6];
    if (esp_efuse_mac_get_default(mac) != ESP_OK || nimble_port_init() != ESP_OK) {
        ESP_LOGE(TAG, "BLE initialization failed");
        return;
    }
    passkey = ((uint32_t)mac[3] << 16 | (uint32_t)mac[4] << 8 | mac[5]) % 1000000;
    ble_hs_cfg.sync_cb = synced;
    ble_hs_cfg.reset_cb = reset;
    ble_hs_cfg.sm_io_cap = BLE_SM_IO_CAP_DISP_ONLY;
    ble_hs_cfg.sm_bonding = 1;
    ble_hs_cfg.sm_mitm = 1;
    ble_hs_cfg.sm_sc = 1;
    ble_hs_cfg.sm_sc_only = 1;
    ble_hs_cfg.sm_our_key_dist = BLE_SM_PAIR_KEY_DIST_ENC | BLE_SM_PAIR_KEY_DIST_ID;
    ble_hs_cfg.sm_their_key_dist = BLE_SM_PAIR_KEY_DIST_ENC | BLE_SM_PAIR_KEY_DIST_ID;
    ble_hs_cfg.store_status_cb = ble_store_util_status_rr;
    ble_store_config_init();
    ble_svc_gap_init();
    ble_svc_gatt_init();
    if (ble_svc_gap_device_name_set(DEVICE_NAME) || ble_gatts_count_cfg(services) ||
        ble_gatts_add_svcs(services)) {
        ESP_LOGE(TAG, "BLE service registration failed");
        return;
    }
    nimble_port_freertos_init(host_task);
}
