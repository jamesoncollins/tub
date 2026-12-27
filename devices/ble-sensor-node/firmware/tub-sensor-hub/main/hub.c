#include <stdatomic.h>
#include "driver/i2c_master.h"
#include "driver/i2c_slave.h"
#include "driver/pulse_cnt.h"
#include "esp_sleep.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "pins.h"
#include "hub_ble_server.h"
#include "esp_timer.h"
#include "esp_random.h"
#include "hal/i2c_ll.h"
#include "nvs_flash.h"
#include "nvs.h"
#include <string.h>

static i2c_master_dev_handle_t adc[3];
static i2c_slave_dev_handle_t panel;
static pcnt_unit_handle_t flow[3];
static registers_t banks[2];
static _Atomic(registers_t *) published;
static bool storage_ready;
static uint8_t selector = 0xff;
static TaskHandle_t worker;
static portMUX_TYPE transport_lock = portMUX_INITIALIZER_UNLOCKED;
typedef struct {
    atomic_bool pending;
    uint32_t ticket;
    uint8_t reg, data[HUB_BLE_MAX_WRITE - 1];
    size_t length;
} mailbox_t;
static mailbox_t wired, wireless;
static uint32_t next_ticket;
static atomic_bool disconnect_pending;

// One slot per transport. A busy slot is never overwritten. The worker
// applies writes in arrival order, including competing first edits.
static void enqueue(mailbox_t *slot, const uint8_t *frame, size_t size)
{
    slot->ticket = next_ticket++;
    slot->reg = frame[0];
    slot->length = size - 1;
    if (slot->length <= sizeof(slot->data))
        memcpy(slot->data, frame + 1, slot->length);
    atomic_store(&slot->pending, true);
}

static uint64_t now_ms(void)
{
    return (uint64_t)esp_timer_get_time() / 1000;
}

bool hub_ble_submit(const uint8_t *frame, size_t size)
{
    if (size < 2 || size > HUB_BLE_MAX_WRITE) return false;
    portENTER_CRITICAL(&transport_lock);
    bool ready = !atomic_load(&disconnect_pending) && !atomic_load(&wireless.pending);
    if (ready) enqueue(&wireless, frame, size);
    portEXIT_CRITICAL(&transport_lock);
    if (ready) xTaskNotifyGive(worker);
    return ready;
}

void hub_ble_disconnected(void)
{
    atomic_store(&disconnect_pending, true);
    xTaskNotifyGive(worker);
}

bool hub_ble_copy(registers_t *copy, uint64_t *now)
{
    // C6 is single-core. Never retain a borrowed bank after rescheduling.
    portENTER_CRITICAL(&transport_lock);
    bool ready = !atomic_load(&disconnect_pending);
    if (ready) {
        *copy = *atomic_load(&published);
        *now = now_ms();
        if (atomic_load(&wireless.pending)) {
            copy->ble_status[HUB_STATUS_LAST_REG] = wireless.reg;
            copy->ble_status[HUB_STATUS_RESULT] = HUB_BUSY;
        }
    }
    portEXIT_CRITICAL(&transport_lock);
    return ready;
}

static void setup_gpio(void)
{
    // Preload the latches while the pads are still inputs.
    ESP_ERROR_CHECK(gpio_set_level(LED_A_N, 1));
    ESP_ERROR_CHECK(gpio_set_level(LED_B_N, 1));
    ESP_ERROR_CHECK(gpio_set_level(METER_EN, 0));
    const gpio_config_t outputs = {.pin_bit_mask = OUTPUTS, .mode = GPIO_MODE_OUTPUT};
    ESP_ERROR_CHECK(gpio_config(&outputs));
    const gpio_config_t wake = {.pin_bit_mask = PIN(WAKE_N), .mode = GPIO_MODE_INPUT};
    ESP_ERROR_CHECK(gpio_config(&wake));
    ESP_ERROR_CHECK(gpio_wakeup_enable(WAKE_N, GPIO_INTR_LOW_LEVEL));
    ESP_ERROR_CHECK(esp_sleep_enable_gpio_wakeup());
}

static void setup_flow(unsigned index, gpio_num_t pin)
{
    const pcnt_unit_config_t unit = {
        .low_limit = -30000, .high_limit = 30000, .flags.accum_count = true,
    };
    ESP_ERROR_CHECK(pcnt_new_unit(&unit, &flow[index]));
    const pcnt_chan_config_t config = {.edge_gpio_num = pin, .level_gpio_num = -1};
    pcnt_channel_handle_t channel;
    ESP_ERROR_CHECK(pcnt_new_channel(flow[index], &config, &channel));
    ESP_ERROR_CHECK(gpio_set_pull_mode(pin, GPIO_FLOATING)); // Driven by Schmitt buffer
    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(channel, PCNT_CHANNEL_EDGE_ACTION_INCREASE,
                                               PCNT_CHANNEL_EDGE_ACTION_HOLD));
    ESP_ERROR_CHECK(pcnt_unit_add_watch_point(flow[index], unit.high_limit));
    ESP_ERROR_CHECK(pcnt_unit_add_watch_point(flow[index], unit.low_limit));
    ESP_ERROR_CHECK(pcnt_unit_enable(flow[index]));
    ESP_ERROR_CHECK(pcnt_unit_clear_count(flow[index]));
    ESP_ERROR_CHECK(pcnt_unit_start(flow[index]));
}

static void setup_sensors(void)
{
    const i2c_master_bus_config_t bus_config = {
        .i2c_port = LP_I2C_NUM_0, .lp_source_clk = LP_I2C_SCLK_DEFAULT,
        .sda_io_num = SENSOR_SDA, .scl_io_num = SENSOR_SCL, .glitch_ignore_cnt = 7,
    };
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus));
    // U1 (J14), U7 (T1–4), U8 (T5–8). No general scan on the shared bus.
    for (unsigned i = 0; i < 3; ++i) {
        const i2c_device_config_t device = {
            .dev_addr_length = I2C_ADDR_BIT_LEN_7,
            .device_address = 0x48 + i, .scl_speed_hz = 100000,
        };
        ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &device, &adc[i]));
    }
}

// ESP32-C6, IDF 5.5 slave v2: the repeated START delivers RX immediately
// before on_request. Copy writes because the driver reuses the RX buffer.
static bool receive(i2c_slave_dev_handle_t dev, const i2c_slave_rx_done_event_data_t *event,
                    void *context)
{
    selector = 0xff;
    if (event->length == 1) {
        if (i2c_ll_is_bus_busy(I2C_LL_GET_HW(I2C_NUM_0)))
            selector = event->buffer[0];
        return false;
    }
    if (!event->length || atomic_load(&wired.pending)) return false;
    enqueue(&wired, event->buffer, event->length);
    BaseType_t wake = pdFALSE;
    vTaskNotifyGiveFromISR(worker, &wake);
    return wake == pdTRUE;
}

static bool request(i2c_slave_dev_handle_t dev, const i2c_slave_request_event_data_t *event,
                    void *context)
{
    // The single-core C6 cannot resume the publishing task during this ISR.
    block_t reply;
    registers_read(atomic_load(&published), selector, now_ms(), reply);
    if (selector == HUB_REG_STATUS && atomic_load(&wired.pending)) {
        reply[HUB_STATUS_LAST_REG] = wired.reg;
        reply[HUB_STATUS_RESULT] = HUB_BUSY;
    }
    selector = 0xff;
    // A complete block fits the hardware FIFO. IDF 5.5's buffered write
    // preserves queued bytes on C6 after a short read. Start clean instead.
    _Static_assert(SOC_I2C_FIFO_LEN >= HUB_BLOCK_BYTES, "J11 block exceeds FIFO");
    i2c_dev_t *hw = I2C_LL_GET_HW(I2C_NUM_0);
    i2c_ll_txfifo_rst(hw);
    i2c_ll_write_txfifo(hw, reply, sizeof(reply));
    i2c_ll_slave_clear_stretch(hw);
    return false;
}

static void setup_panel(void)
{
    const i2c_slave_config_t config = {
        .i2c_port = I2C_NUM_0, .clk_source = I2C_CLK_SRC_DEFAULT,
        .sda_io_num = PANEL_SDA, .scl_io_num = PANEL_SCL,
        .slave_addr = CONFIG_HUB_PANEL_ADDRESS, .addr_bit_len = I2C_ADDR_BIT_LEN_7,
        .send_buf_depth = 64, .receive_buf_depth = 64,
    };
    ESP_ERROR_CHECK(i2c_new_slave_device(&config, &panel));
    const i2c_slave_event_callbacks_t callbacks = {.on_request = request, .on_receive = receive};
    ESP_ERROR_CHECK(i2c_slave_register_event_callbacks(panel, &callbacks, NULL));
}

static bool save_settings(const settings_t *s)
{
    nvs_handle_t handle;
    if (!storage_ready || nvs_open("hub", NVS_READWRITE, &handle) != ESP_OK) return false;
    bool ok = nvs_set_blob(handle, "settings_v1", s, sizeof(*s)) == ESP_OK &&
              nvs_commit(handle) == ESP_OK;
    nvs_close(handle);
    return ok;
}

static void load_settings(void)
{
    // Never erase other NVS data if the partition cannot be opened.
    storage_ready = nvs_flash_init() == ESP_OK;
    nvs_handle_t handle;
    settings_t saved;
    size_t size = sizeof(saved);
    bool found = false;
    if (storage_ready && nvs_open("hub", NVS_READONLY, &handle) == ESP_OK) {
        found = nvs_get_blob(handle, "settings_v1", &saved, &size) == ESP_OK &&
                size == sizeof(saved);
        nvs_close(handle);
    }
    uint64_t session;
    esp_fill_random(&session, sizeof(session));
    registers_init(&banks[0], session, found ? &saved : NULL);
    atomic_store(&published, &banks[0]);
}

static registers_t *next_bank(void)
{
    registers_t *current = atomic_load(&published);
    registers_t *next = current == banks ? &banks[1] : &banks[0];
    *next = *current;
    return next;
}

static void update(void)
{
    registers_t *r = next_bank();
    portENTER_CRITICAL(&transport_lock);
    bool disconnected = atomic_load(&disconnect_pending);
    mailbox_t *slot = atomic_load(&wired.pending) ? &wired : NULL;
    if (!disconnected && atomic_load(&wireless.pending) &&
        (!slot || (int32_t)(wireless.ticket - slot->ticket) < 0))
        slot = &wireless;
    portEXIT_CRITICAL(&transport_lock);
    uint64_t now = now_ms();
    for (unsigned i = 0; i < HUB_FLOW_COUNT; ++i) {
        int count;
        ESP_ERROR_CHECK(pcnt_unit_get_count(flow[i], &count));
        registers_flow(r, i, (uint32_t)count, now);
    }
    registers_expire(r, now, disconnected);
    if (slot) {
        uint8_t old = r->outputs;
        if (slot == &wired)
            registers_write(r, slot->reg, slot->data, slot->length, now, save_settings);
        else
            registers_ble_write(r, slot->reg, slot->data, slot->length, now, save_settings);
        if (old != r->outputs) {
            ESP_ERROR_CHECK(gpio_set_level(METER_EN, !!(r->outputs & HUB_METER_ON)));
            ESP_ERROR_CHECK(gpio_set_level(LED_A_N, !(r->outputs & HUB_LED_A_ON)));
            ESP_ERROR_CHECK(gpio_set_level(LED_B_N, !(r->outputs & HUB_LED_B_ON)));
        }
    }
    portENTER_CRITICAL(&transport_lock);
    atomic_store(&published, r);
    if (slot) atomic_store(&slot->pending, false);
    if (disconnected) {
        atomic_store(&wireless.pending, false);
        atomic_store(&disconnect_pending, false);
    }
    portEXIT_CRITICAL(&transport_lock);
}

static bool adc_read(unsigned chip, uint8_t reg, uint16_t *value)
{
    uint8_t bytes[2];
    if (i2c_master_transmit_receive(adc[chip], &reg, 1, bytes, 2, 20) != ESP_OK)
        return false;
    *value = ((uint16_t)bytes[0] << 8) | bytes[1];
    return true;
}

static void sample(void)
{
    uint8_t responses = HUB_U1_OK | HUB_U7_OK | HUB_U8_OK;
    const unsigned first[] = {HUB_ADC, HUB_NTC, HUB_NTC + 4};
    for (unsigned ch = 0; ch < 4; ++ch) {
        // Start the three ADS1015s in parallel, single-ended, 1600 SPS,
        // single-shot, comparator off. U1 uses ±4.096 V, U7/U8 ±2.048 V.
        for (unsigned chip = 0; chip < 3; ++chip) {
            uint16_t config = 0xc183 | (ch << 12) | (chip ? 0x0400 : 0x0200);
            uint8_t command[] = {1, config >> 8, config & 0xff};
            if ((responses & (1u << chip)) &&
                i2c_master_transmit(adc[chip], command, sizeof(command), 20) != ESP_OK)
                responses &= ~(1u << chip);
        }
        vTaskDelay(1);
        for (unsigned chip = 0; chip < 3; ++chip) {
            bool ok = responses & (1u << chip);
            uint16_t word = 0;
            if (ok) {
                uint64_t deadline = now_ms() + 25;
                while ((ok = adc_read(chip, 1, &word)) && !(word & 0x8000)) {
                    if (now_ms() >= deadline) {
                        ok = false;
                        break;
                    }
                    vTaskDelay(1);
                }
                ok = ok && adc_read(chip, 0, &word);
            }
            if (!ok) responses &= ~(1u << chip);
            registers_t *r = next_bank();
            registers_analog(r, first[chip] + ch, (int16_t)word / 16, ok, now_ms());
            atomic_store(&published, r);
            if (atomic_load(&wired.pending) || atomic_load(&wireless.pending) ||
                atomic_load(&disconnect_pending)) update();
        }
    }
    registers_t *r = next_bank();
    registers_adc_status(r, responses);
    atomic_store(&published, r);
}

static void serve(void *context)
{
    worker = xTaskGetCurrentTaskHandle();
    setup_panel();
#ifdef CONFIG_BT_NIMBLE_ENABLED
    if (storage_ready) hub_ble_start();
#endif
    uint64_t previous = 0;
    bool first = true;
    for (;;) {
        update();
        uint32_t period = hub_get_u32(atomic_load(&published)->active.intervals);
        uint64_t now = now_ms();
        if (first || now - previous >= period) {
            previous = now;
            first = false;
            sample();
        }
        ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(20));
    }
}

void app_main(void)
{
    setup_gpio();
    load_settings();
    setup_flow(0, FLOW1);
    setup_flow(1, FLOW2);
    setup_flow(2, FLOW3);
    setup_sensors();
    ESP_ERROR_CHECK(xTaskCreate(serve, "hub", 8192, NULL, 5, NULL)
                    == pdPASS ? ESP_OK : ESP_ERR_NO_MEM);
}
