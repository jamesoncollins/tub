#include "hub_ble_server.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static registers_t hub;
static settings_t flash;
static block_t data;

static bool save(const settings_t *settings)
{
    flash = *settings;
    return true;
}

static void write_ok(uint8_t reg, const uint8_t *p, uint64_t now)
{
    registers_write(&hub, reg, p, hub_write_size(reg), now, save);
    assert(hub.status[HUB_STATUS_RESULT] == HUB_OK);
}

static void command(uint8_t cmd, uint64_t now)
{
    write_ok(HUB_REG_COMMAND, &cmd, now);
}

static void measurements(void)
{
    registers_init(&hub, 42, NULL);
    registers_read(&hub, HUB_REG_STATUS, 0, data);
    assert(hub_get_u16(data + HUB_STATUS_STALE) == 0x7fff);
    registers_read(&hub, 0x31, 0, data);
    assert(hub_get_u32(data + HUB_AGE_MS) == 0);
    registers_read(&hub, 0x11, 0, data);
    assert(hub_get_u32(data + HUB_AGE_MS) == UINT32_MAX);
    registers_analog(&hub, HUB_NTC, 1024, true, 100);
    registers_adc_status(&hub, 7);
    registers_read(&hub, 0x11, 200, data);
    assert(hub_get_i32(data + HUB_ANALOG_VALUE) == 25000);
    assert(hub_get_u16(data + HUB_SAMPLE_SEQ) == 1);
    registers_read(&hub, 0x11, 300, data);
    assert(hub_get_u16(data + HUB_SAMPLE_SEQ) == 1);
    assert(!(data[0] & HUB_STALE));
    command(HUB_CMD_CAPTURE, 400);
    registers_analog(&hub, HUB_NTC, 1024, true, 1100);
    registers_read(&hub, 0x11, 1100, data);
    assert(hub_get_u16(data + HUB_SAMPLE_SEQ) == 2);
    registers_analog(&hub, HUB_NTC, 2047, true, 1200);
    registers_read(&hub, 0x11, 1201, data);
    assert(data[0] == (HUB_HAS_VALUE | HUB_RAW_VALID));
    assert(data[1] == HUB_FAULT_OPEN && hub_get_i32(data + HUB_ANALOG_RAW) == 2047);
    assert(hub_get_i32(data + HUB_ANALOG_VALUE) == 25000);
    registers_read(&hub, 0x00, 3099, data);
    assert(data[0] == 0x87 && !(hub_get_u16(data + HUB_STATUS_STALE) & 1));
    registers_read(&hub, 0x00, 3100, data);
    assert(hub_get_u16(data + HUB_STATUS_STALE) & 1);
    registers_read(&hub, 0x31, 3200, data);
    assert(data[0] == (HUB_VALID | HUB_HAS_VALUE | HUB_RAW_VALID));
    assert(hub_get_u16(data + HUB_SAMPLE_SEQ) == 1);
    assert(hub_get_u32(data + HUB_AGE_MS) == 300);
    registers_analog(&hub, HUB_ADC + 3, 1500, true, 3300);
    registers_read(&hub, 0x1f, 3300, data);
    assert(hub_get_i32(data + HUB_ANALOG_VALUE) == 3000);
    registers_analog(&hub, HUB_ADC + 3, 0, false, 3400);
    registers_read(&hub, 0x1f, 3500, data);
    assert(data[0] == HUB_HAS_VALUE && data[1] == HUB_FAULT_IO);
    assert(hub_get_i32(data + HUB_ANALOG_VALUE) == 3000);
}

static void settings(void)
{
    registers_init(&hub, 1, NULL);
    uint8_t intervals[8];
    hub_put_u32(intervals, 500);
    hub_put_u32(intervals + 4, 99);
    registers_write(&hub, 0x50, intervals, 7, 0, save);
    assert(hub.status[5] == HUB_BAD_LENGTH);
    registers_write(&hub, 0x50, intervals, 8, 0, save);
    assert(hub.status[5] == HUB_BAD_VALUE);
    registers_read(&hub, 0x50, 0, data);
    assert(hub_get_u32(data) == 1000 && hub.status[3] == 0);
    hub_put_u32(intervals + 4, 2000);
    write_ok(0x50, intervals, 0);
    assert(hub.status[3] == 1);
    uint8_t cmd = HUB_CMD_SAVE;
    registers_write(&hub, 0x80, &cmd, 1, 0, NULL);
    assert(hub.status[5] == HUB_SAVE_FAILED && hub.status[3] == 1);
    command(HUB_CMD_SAVE, 0);
    assert(!hub.status[3] && hub_get_u32(hub.status + HUB_STATUS_WRITE_SEQ) == 5);
    command(HUB_CMD_DEFAULTS, 0);
    assert(hub_get_u32(hub.active.intervals) == 1000 && hub.status[3]);
    registers_init(&hub, 2, &flash);
    assert(hub_get_u32(hub.active.intervals) == 500 && !hub.outputs);
    for (unsigned reg = 0; reg < 256; ++reg) {
        registers_read(&hub, reg, 0, data);
        if (!hub_readable(reg))
            for (unsigned i = 0; i < sizeof(data); ++i) assert(data[i] == 0xff);
        if (!hub_write_size(reg)) {
            registers_write(&hub, reg, &cmd, 1, 0, save);
            assert(hub.status[5] == (hub_readable(reg) ? HUB_READ_ONLY : HUB_BAD_REGISTER));
        }
    }
}

static void totals(void)
{
    registers_init(&hub, 42, NULL);
    registers_flow(&hub, 0, UINT32_MAX - 50, 0);
    uint8_t power = HUB_METER_ON, factor[4];
    write_ok(HUB_REG_OUTPUTS, &power, 0);
    hub_put_u32(factor, 100000);
    write_ok(HUB_REG_FLOW_CAL, factor, 0);
    registers_flow(&hub, 0, 49, 1000);
    registers_read(&hub, 0x19, 1000, data);
    assert(hub_get_u32(data + HUB_RATE_ML_MIN) == 60000);
    assert(hub_get_u64(data + HUB_VOLUME_UL) == 1000000);
    hub_put_u32(factor, 200000);
    write_ok(HUB_REG_FLOW_CAL, factor, 1000);
    registers_flow(&hub, 0, 149, 2000);
    command(HUB_CMD_CAPTURE, 2000);
    command(HUB_CMD_RESET_TOTALS, 2100);
    registers_read(&hub, 0x19, 2100, data);
    assert(!hub_get_u64(data + HUB_PULSES) && !hub_get_u64(data + HUB_VOLUME_UL));
    assert(hub_get_u64(hub.status + HUB_STATUS_SESSION) == 43);
    registers_read(&hub, 0x39, 2100, data);
    assert(hub_get_u64(data + HUB_PULSES) == 200);
    assert(hub_get_u64(data + HUB_VOLUME_UL) == 1500000);
    assert(hub_get_u32(data + HUB_RATE_ML_MIN) == 30000);
}

static uint8_t ble_command(uint8_t cmd, uint64_t now)
{
    registers_ble_write(&hub, HUB_REG_COMMAND, &cmd, 1, now, save);
    return hub.ble_status[HUB_STATUS_RESULT];
}

static void ownership(void)
{
    registers_init(&hub, 42, NULL);
    uint8_t periods[8], power = HUB_METER_ON;
    hub_put_u32(periods, 250);
    hub_put_u32(periods + 4, 0);
    registers_ble_write(&hub, HUB_REG_INTERVALS, periods, 8, 1, save);
    assert(!hub.owner && hub.ble_status[HUB_STATUS_RESULT] == HUB_BAD_VALUE);
    hub_put_u32(periods + 4, 500);
    registers_ble_write(&hub, HUB_REG_INTERVALS, periods, 8, 10, save);
    registers_read(&hub, HUB_REG_STATUS, 11, data);
    assert((data[0] & HUB_LOCK_BLE) && !hub_get_u32(data + HUB_STATUS_WRITE_SEQ));
    assert(hub_get_u32(hub.ble_status + HUB_STATUS_WRITE_SEQ) == 2);
    uint8_t cmd = HUB_CMD_SAVE;
    registers_write(&hub, HUB_REG_COMMAND, &cmd, 1, 12, save);
    assert(hub.status[HUB_STATUS_RESULT] == HUB_LOCKED);
    assert(hub.ble_status[HUB_STATUS_RESULT] == HUB_OK);
    write_ok(HUB_REG_OUTPUTS, &power, 13);
    command(HUB_CMD_CAPTURE, 14);
    assert(ble_command(HUB_CMD_CAPTURE, 15) == HUB_OK);
    assert(hub_get_u64(hub.snapshot[0] + HUB_META_TIME_MS) == 14);
    assert(hub_get_u64(hub.ble_snapshot[0] + HUB_META_TIME_MS) == 15);
    assert(ble_command(HUB_CMD_RENEW, 50000) == HUB_OK);
    registers_expire(&hub, 109999, false);
    assert(hub.owner == HUB_LOCK_BLE);
    registers_expire(&hub, 110000, false);
    assert(!hub.owner && hub_get_u32(hub.active.intervals) == 1000);
    assert(hub.outputs == power && !hub.status[HUB_STATUS_DIRTY]);
    assert(ble_command(HUB_CMD_SAVE, 110001) == HUB_NO_LOCK);

    write_ok(HUB_REG_INTERVALS, periods, 110002);
    assert(ble_command(HUB_CMD_CANCEL, 110003) == HUB_LOCKED);
    registers_expire(&hub, 110004, true);
    assert(hub.owner == HUB_LOCK_I2C && hub_get_u32(hub.active.intervals) == 250);
    assert(!hub_get_u32(hub.ble_snapshot[0] + HUB_META_ID));
    assert(hub_get_u32(hub.snapshot[0] + HUB_META_ID) == 1);
    command(HUB_CMD_SAVE, 110005);
    assert(!hub.owner);
    assert(ble_command(HUB_CMD_DEFAULTS, 110006) == HUB_OK);
    registers_ble_write(&hub, HUB_REG_COMMAND, &cmd, 1, 110007, NULL);
    assert(hub.owner == HUB_LOCK_BLE && hub.ble_status[5] == HUB_SAVE_FAILED);
    registers_expire(&hub, 110008, true);
    assert(!hub.owner && hub_get_u32(hub.active.intervals) == 250);
    assert(!hub_get_u32(hub.ble_status + HUB_STATUS_WRITE_SEQ));
    assert(ble_command(HUB_CMD_DEFAULTS, 110009) == HUB_OK);
    assert(ble_command(HUB_CMD_CANCEL, 110010) == HUB_OK);
    assert(hub_get_u32(hub.active.intervals) == 250);
}

static void characteristics(void)
{
    registers_init(&hub, 42, NULL);
    uint8_t bytes[HUB_BLE_BANK_BYTES], frozen[HUB_BLE_BANK_BYTES];
    const unsigned lengths[] = {32, 256, 96, 128, 512};
    for (unsigned i = 0; i < 5; ++i) {
        hub_ble_value_t v = {HUB_BLE_STATUS + i, bytes, 0};
        assert(hub_ble_authorized(v.id, false, false));
        assert(hub_ble_read(&v, 0, &hub, 1) && v.length == lengths[i]);
    }
    for (unsigned id = HUB_BLE_SETTINGS; id <= HUB_BLE_SNAPSHOT; ++id) {
        assert(!hub_ble_authorized(id, false, false));
        assert(!hub_ble_authorized(id, false, true));
        assert(!hub_ble_authorized(id, true, false));
        assert(hub_ble_authorized(id, true, true));
    }
    registers_analog(&hub, HUB_NTC, 1024, true, 20);
    uint8_t outputs = 7;
    write_ok(HUB_REG_OUTPUTS, &outputs, 25);
    hub_ble_value_t all = {HUB_BLE_ALL, bytes, 0};
    assert(!hub_ble_read(&all, 22, NULL, 0));
    assert(hub_ble_read(&all, 0, &hub, 30));
    assert(bytes[HUB_META_OUTPUTS] == 0);
    assert(hub_get_i32(bytes + 32 + HUB_ANALOG_VALUE) == 25000);
    memcpy(frozen, bytes, sizeof(bytes));
    registers_analog(&hub, HUB_NTC, 700, true, 50);
    for (unsigned offset = 22; offset < 512; offset += 22) {
        assert(hub_ble_read(&all, offset, NULL, 0));
        assert(!memcmp(bytes, frozen, sizeof(bytes)));
    }
    assert(!hub_ble_read(&all, 513, NULL, 0));
    assert(hub_ble_read(&all, 0, &hub, 60));
    assert(hub_get_i32(bytes + 32 + HUB_ANALOG_VALUE) != 25000);
    assert(ble_command(HUB_CMD_CAPTURE, 70) == HUB_OK);
    assert(ble_command(HUB_CMD_DEFAULTS, 80) == HUB_OK);
    hub_ble_value_t v = {HUB_BLE_SNAPSHOT, bytes, 0};
    assert(hub_ble_read(&v, 0, &hub, 90) && v.length == 512);
    assert(hub_get_u64(bytes + HUB_META_TIME_MS) == 70);
    v.id = HUB_BLE_SETTINGS;
    assert(hub_ble_read(&v, 0, &hub, 90) && v.length == 148);
    assert(hub_get_u32(bytes + 8) == 10000 && hub_get_u32(bytes + 116) == 1000000);
    v.id = HUB_BLE_RESULT;
    assert(hub_ble_read(&v, 0, &hub, 90) && v.length == 32);
    assert((bytes[0] & HUB_LOCK_BLE) && hub_get_u32(bytes + HUB_STATUS_WRITE_SEQ) == 2);
    v.id = HUB_BLE_STATUS;
    assert(hub_ble_read(&v, 0, &hub, 90));
    assert(!(bytes[0] & HUB_LOCK_BLE) && !hub_get_u64(bytes + HUB_STATUS_WRITE_SEQ));
}

int main(void)
{
    measurements();
    settings();
    totals();
    ownership();
    characteristics();
    puts("Hub register tests passed");
    return 0;
}
