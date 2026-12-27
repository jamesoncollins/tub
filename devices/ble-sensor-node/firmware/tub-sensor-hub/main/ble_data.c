#include "hub_ble_server.h"
#include <string.h>

_Static_assert(sizeof(settings_t) == HUB_BLE_SETTINGS_BYTES, "Settings wire format changed");
_Static_assert(BANK_SIZE * HUB_BLOCK_BYTES == HUB_BLE_BANK_BYTES, "Unexpected bank size");

bool hub_ble_authorized(uint16_t id, bool encrypted, bool authenticated)
{
    return (id >= HUB_BLE_STATUS && id <= HUB_BLE_ALL) || (encrypted && authenticated);
}

static size_t encode(const registers_t *r, uint16_t id, uint64_t now, uint8_t *out)
{
    unsigned first, count;
    switch (id) {
    case HUB_BLE_STATUS:
    case HUB_BLE_RESULT:
        registers_read(r, HUB_REG_STATUS, now, out);
        // Keep the J11 sequence, snapshot and result private to that interface.
        out[HUB_STATUS_LAST_REG] = r->ble_status[HUB_STATUS_LAST_REG];
        out[HUB_STATUS_RESULT] = r->ble_status[HUB_STATUS_RESULT];
        memcpy(out + HUB_STATUS_WRITE_SEQ, r->ble_status + HUB_STATUS_WRITE_SEQ, 8);
        if (id == HUB_BLE_STATUS) {
            out[HUB_STATUS_ADC] &= HUB_POLL_DONE | HUB_U1_OK | HUB_U7_OK | HUB_U8_OK;
            memset(out + HUB_STATUS_DIRTY, 0, 3);
            memset(out + HUB_STATUS_WRITE_SEQ, 0, 8);
        }
        return HUB_BLOCK_BYTES;
    case HUB_BLE_SETTINGS:
        memcpy(out, &r->active, sizeof(r->active));
        return sizeof(r->active);
    case HUB_BLE_OUTPUTS:
        out[0] = r->outputs;
        return 1;
    case HUB_BLE_SNAPSHOT:
        memcpy(out, r->ble_snapshot, sizeof(r->ble_snapshot));
        return sizeof(r->ble_snapshot);
    case HUB_BLE_TEMPERATURES: first = HUB_NTC; count = HUB_NTC_COUNT; break;
    case HUB_BLE_FLOWS: first = HUB_FLOW; count = HUB_FLOW_COUNT; break;
    case HUB_BLE_ANALOG: first = HUB_ADC; count = HUB_ADC_COUNT; break;
    case HUB_BLE_ALL: first = HUB_META; count = BANK_SIZE; break;
    default: return 0;
    }
    for (unsigned i = 0; i < count; ++i)
        registers_read(r, HUB_REG_LIVE + first + i, now, out + i * HUB_BLOCK_BYTES);
    if (id == HUB_BLE_ALL) out[HUB_META_OUTPUTS] = 0;
    return count * HUB_BLOCK_BYTES;
}

bool hub_ble_read(hub_ble_value_t *value, uint16_t offset, const registers_t *copy, uint64_t now)
{
    if (!offset) value->length = encode(copy, value->id, now, value->bytes);
    return value->length && offset <= value->length;
}
