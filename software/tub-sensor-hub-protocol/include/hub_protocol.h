#ifndef TUB_HUB_PROTOCOL_H
#define TUB_HUB_PROTOCOL_H

#include <stdint.h>

/* J11 v1.2. All offsets count bytes within one block. See register-map.md. */
enum {
    HUB_VERSION_MAJOR = 1, HUB_VERSION_MINOR = 2,
    HUB_DEFAULT_ADDRESS = 0x32, HUB_BLOCK_BYTES = 32,
    HUB_NTC_COUNT = 8, HUB_FLOW_COUNT = 3, HUB_ADC_COUNT = 4,

    HUB_REG_STATUS = 0x00, HUB_REG_LIVE = 0x10, HUB_REG_SNAPSHOT = 0x30,
    HUB_REG_INTERVALS = 0x50, HUB_REG_OUTPUTS = 0x51,
    HUB_REG_NTC_CAL = 0x60, HUB_REG_FLOW_CAL = 0x68, HUB_REG_ADC_CAL = 0x70,
    HUB_REG_COMMAND = 0x80,

    /* Relative to LIVE or SNAPSHOT, with zero-based channel indices. */
    HUB_META = 0, HUB_NTC = 1, HUB_FLOW = 9, HUB_ADC = 12,

    HUB_CMD_CAPTURE = 1, HUB_CMD_SAVE = 2,
    HUB_CMD_RESET_TOTALS = 3, HUB_CMD_DEFAULTS = 4,
    HUB_CMD_RENEW = 5, HUB_CMD_CANCEL = 6, HUB_LOCK_MS = 60000,

    HUB_OK = 0, HUB_BAD_REGISTER = 1, HUB_BAD_LENGTH = 2,
    HUB_BAD_VALUE = 3, HUB_READ_ONLY = 4, HUB_SAVE_FAILED = 5,
    HUB_BUSY = 6, HUB_LOCKED = 7, HUB_NO_LOCK = 8,

    HUB_STATUS_ADC = 0, HUB_STATUS_MAJOR = 1, HUB_STATUS_MINOR = 2,
    HUB_STATUS_DIRTY = 3, HUB_STATUS_LAST_REG = 4, HUB_STATUS_RESULT = 5,
    HUB_STATUS_STALE = 6, HUB_STATUS_WRITE_SEQ = 8, HUB_STATUS_SNAPSHOT_ID = 12,
    HUB_STATUS_SESSION = 16, HUB_STATUS_UPTIME_MS = 24,
    HUB_U1_OK = 1, HUB_U7_OK = 2, HUB_U8_OK = 4, HUB_POLL_DONE = 0x80,
    HUB_LOCK_I2C = 0x08, HUB_LOCK_BLE = 0x10,

    HUB_META_SESSION = 0, HUB_META_TIME_MS = 8, HUB_META_ID = 16,
    HUB_META_ADC = 20, HUB_META_OUTPUTS = 21,
    HUB_FLAG_OFFSET = 0, HUB_FAULT_OFFSET = 1, HUB_SAMPLE_SEQ = 2, HUB_AGE_MS = 4,
    HUB_VALID = 1, HUB_HAS_VALUE = 2, HUB_RAW_VALID = 4, HUB_STALE = 8,
    HUB_FAULT_IO = 1, HUB_FAULT_OPEN = 2, HUB_FAULT_SHORT = 4,
    HUB_FAULT_RANGE = 8, HUB_FAULT_UNCALIBRATED = 16, HUB_FAULT_POWER_OFF = 32,

    HUB_ANALOG_RAW = 8, HUB_ANALOG_VALUE = 12,
    HUB_RATE_ML_MIN = 8, HUB_WINDOW_MS = 12, HUB_PULSES = 16, HUB_VOLUME_UL = 24,

    HUB_TEMPERATURE_MS = 0, HUB_FLOW_MS = 4,
    HUB_METER_ON = 1, HUB_LED_A_ON = 2, HUB_LED_B_ON = 4,
    HUB_NTC_R25_OHM = 0, HUB_NTC_BETA_K = 4, HUB_NTC_OFFSET_MC = 8,
    HUB_FLOW_MILLIPULSES_L = 0, HUB_ADC_GAIN_PPM = 0, HUB_ADC_OFFSET_UV = 4
};

/* Zero means no payload is accepted. A selector-only write prepares a read. */
static inline unsigned hub_write_size(uint8_t reg)
{
    if (reg == HUB_REG_OUTPUTS || reg == HUB_REG_COMMAND) return 1;
    if (reg == HUB_REG_INTERVALS) return 8;
    if (reg >= HUB_REG_NTC_CAL && reg < HUB_REG_NTC_CAL + HUB_NTC_COUNT) return 12;
    if (reg >= HUB_REG_FLOW_CAL && reg < HUB_REG_FLOW_CAL + HUB_FLOW_COUNT) return 4;
    if (reg >= HUB_REG_ADC_CAL && reg < HUB_REG_ADC_CAL + HUB_ADC_COUNT) return 8;
    return 0;
}

static inline int hub_readable(uint8_t reg)
{
    return reg == HUB_REG_STATUS ||
           (reg >= HUB_REG_LIVE && reg < HUB_REG_LIVE + HUB_ADC + HUB_ADC_COUNT) ||
           (reg >= HUB_REG_SNAPSHOT && reg < HUB_REG_SNAPSHOT + HUB_ADC + HUB_ADC_COUNT) ||
           (reg != HUB_REG_COMMAND && hub_write_size(reg) != 0);
}

/* No structure packing or aligned loads required on either MCU. */
static inline uint16_t hub_get_u16(const uint8_t *p)
{
    return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}

static inline void hub_put_u16(uint8_t *p, uint16_t value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
}

static inline uint32_t hub_get_u32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static inline int32_t hub_get_i32(const uint8_t *p)
{
    uint32_t u = hub_get_u32(p);
    return u <= INT32_MAX ? (int32_t)u : -1 - (int32_t)(~u);
}

static inline uint64_t hub_get_u64(const uint8_t *p)
{
    return (uint64_t)hub_get_u32(p) | ((uint64_t)hub_get_u32(p + 4) << 32);
}

static inline void hub_put_u32(uint8_t *p, uint32_t value)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = (uint8_t)(value >> (8 * i));
}

static inline void hub_put_u64(uint8_t *p, uint64_t value)
{
    hub_put_u32(p, (uint32_t)value);
    hub_put_u32(p + 4, (uint32_t)(value >> 32));
}

#endif
