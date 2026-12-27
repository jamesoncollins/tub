#include "hub_ble.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Print the implemented access table for the Markdown comparison. */
static void check_directory(void)
{
    unsigned reads = 0, writes = 0;
    for (unsigned i = 0; i < 256; ++i) {
        uint8_t reg = (uint8_t)i;
        int readable = hub_readable(reg);
        unsigned size = hub_write_size(reg);
        assert(size <= HUB_BLOCK_BYTES);
        if (!readable && !size) continue;
        printf("%02X %s%s %u\n", i, readable ? "R" : "", size ? "W" : "", size);
        reads += readable;
        writes += size != 0;
    }
    assert(reads == 50 && writes == 18);
}

int main(void)
{
    const uint8_t uuid[] = { HUB_BLE_UUID_LE(HUB_BLE_WRITE) };
    const uint8_t expected[] = { 0xab,0x57,0x2c,0xbd,0xd6,0xf4,0xf0,0x94,
                                 0x24,0x48,0x8b,0xe4,0x03,0x20,0xc4,0x37 };
    assert(sizeof(uuid) == sizeof(expected) && !memcmp(uuid, expected, sizeof(uuid)));
    assert(HUB_BLE_BANK_BYTES == 512 && HUB_BLE_SETTINGS_BYTES == 148);
    assert(HUB_VERSION_MAJOR == 1 && HUB_VERSION_MINOR == 2);
    assert(HUB_CMD_RENEW == 5 && HUB_CMD_CANCEL == 6);
    assert(HUB_STATUS_STALE == 6 && HUB_STALE == 8);
    assert(HUB_DEFAULT_ADDRESS == 0x32 && HUB_BLOCK_BYTES == 32);
    assert((HUB_POLL_DONE | HUB_U1_OK | HUB_U7_OK | HUB_U8_OK) == 0x87);
    assert(HUB_REG_LIVE + HUB_NTC == 0x11);
    assert(HUB_REG_SNAPSHOT + HUB_FLOW == 0x39);
    assert(HUB_REG_SNAPSHOT + HUB_ADC + HUB_ADC_COUNT - 1 == 0x3f);
    assert(HUB_REG_COMMAND == 0x80 && HUB_CMD_CAPTURE == 1 && HUB_CMD_SAVE == 2);
    assert(HUB_CMD_RESET_TOTALS == 3 && HUB_CMD_DEFAULTS == 4);
    assert(HUB_VOLUME_UL + 8 == HUB_BLOCK_BYTES);
    assert(HUB_STATUS_UPTIME_MS + 8 == HUB_BLOCK_BYTES);

    uint8_t data[HUB_BLOCK_BYTES] = {0};
    hub_put_u32(data + HUB_ANALOG_VALUE, 38500);
    assert(memcmp(data + 12, "\x64\x96\x00\x00", 4) == 0);
    hub_put_u32(data + 1, (uint32_t)-12500);
    assert(hub_get_i32(data + 1) == -12500);
    hub_put_u32(data, (uint32_t)INT32_MIN);
    assert(hub_get_i32(data) == INT32_MIN);
    hub_put_u64(data + HUB_PULSES, UINT64_C(0x0102030405060708));
    hub_put_u64(data + HUB_VOLUME_UL, UINT64_MAX);
    assert(memcmp(data + 16, "\x08\x07\x06\x05\x04\x03\x02\x01", 8) == 0);
    assert(hub_get_u64(data + 16) == UINT64_C(0x0102030405060708));
    assert(hub_get_u64(data + 24) == UINT64_MAX);
    check_directory();
    return 0;
}
