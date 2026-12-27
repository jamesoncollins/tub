#include "registers.h"
#include <math.h>
#include <string.h>

static void defaults(settings_t *s)
{
    memset(s, 0, sizeof(*s));
    hub_put_u32(s->intervals + HUB_TEMPERATURE_MS, 1000);
    hub_put_u32(s->intervals + HUB_FLOW_MS, 1000);
    for (unsigned i = 0; i < HUB_NTC_COUNT; ++i) {
        hub_put_u32(s->ntc[i] + HUB_NTC_R25_OHM, 10000);
        hub_put_u32(s->ntc[i] + HUB_NTC_BETA_K, 3950);
    }
    for (unsigned i = 0; i < HUB_ADC_COUNT; ++i)
        hub_put_u32(s->adc[i] + HUB_ADC_GAIN_PPM, 1000000);
}

static size_t setting_offset(uint8_t reg)
{
    if (reg == HUB_REG_INTERVALS) return offsetof(settings_t, intervals);
    if (reg >= HUB_REG_ADC_CAL)
        return offsetof(settings_t, adc) + (reg - HUB_REG_ADC_CAL) * 8;
    if (reg >= HUB_REG_FLOW_CAL)
        return offsetof(settings_t, flow) + (reg - HUB_REG_FLOW_CAL) * 4;
    return offsetof(settings_t, ntc) + (reg - HUB_REG_NTC_CAL) * 12;
}

static bool valid_settings(const settings_t *s)
{
    for (unsigned i = 0; i < 8; i += 4) {
        uint32_t ms = hub_get_u32(s->intervals + i);
        if (ms < 100 || ms > 60000) return false;
    }
    for (unsigned i = 0; i < HUB_NTC_COUNT; ++i) {
        uint32_t ohms = hub_get_u32(s->ntc[i] + HUB_NTC_R25_OHM);
        uint32_t beta = hub_get_u32(s->ntc[i] + HUB_NTC_BETA_K);
        int32_t offset = hub_get_i32(s->ntc[i] + HUB_NTC_OFFSET_MC);
        if (!ohms || ohms > 1000000 || !beta || beta > 10000 ||
            offset < -20000 || offset > 20000) return false;
    }
    for (unsigned i = 0; i < HUB_ADC_COUNT; ++i) {
        uint32_t gain = hub_get_u32(s->adc[i] + HUB_ADC_GAIN_PPM);
        int32_t offset = hub_get_i32(s->adc[i] + HUB_ADC_OFFSET_UV);
        if (gain < 500000 || gain > 1500000 || offset < -500000 || offset > 500000)
            return false;
    }
    return true;
}

static void failed(uint8_t *b, uint8_t fault, bool raw)
{
    b[HUB_FLAG_OFFSET] = (b[HUB_FLAG_OFFSET] & HUB_HAS_VALUE) | (raw ? HUB_RAW_VALID : 0);
    b[HUB_FAULT_OFFSET] = fault;
}

static void completed(registers_t *r, unsigned slot, uint64_t now)
{
    uint8_t *b = r->live[slot];
    b[HUB_FLAG_OFFSET] = HUB_VALID | HUB_HAS_VALUE | HUB_RAW_VALID;
    b[HUB_FAULT_OFFSET] = 0;
    hub_put_u16(b + HUB_SAMPLE_SEQ, hub_get_u16(b + HUB_SAMPLE_SEQ) + 1);
    r->good_ms[slot] = now;
}

void registers_analog(registers_t *r, unsigned slot, int raw, bool ok, uint64_t now)
{
    uint8_t *b = r->live[slot];
    if (!ok) {
        failed(b, HUB_FAULT_IO, false);
        return;
    }
    hub_put_u32(b + HUB_ANALOG_RAW, (uint32_t)raw);
    double value;
    if (slot >= HUB_ADC) {
        const uint8_t *cal = r->active.adc[slot - HUB_ADC];
        value = raw * 2.0 * hub_get_u32(cal + HUB_ADC_GAIN_PPM) / 1e6
              + hub_get_i32(cal + HUB_ADC_OFFSET_UV) / 1000.0;
    } else {
        if (raw <= 0 || raw >= 2047) {
            failed(b, raw <= 0 ? HUB_FAULT_SHORT : HUB_FAULT_OPEN, true);
            return;
        }
        const uint8_t *cal = r->active.ntc[slot - HUB_NTC];
        double ohms = 10000.0 * raw / (2048 - raw);
        double inverse = 1.0 / 298.15 + log(ohms / hub_get_u32(cal + HUB_NTC_R25_OHM))
                       / hub_get_u32(cal + HUB_NTC_BETA_K);
        if (inverse <= 0 || inverse < 1000.0 / INT32_MAX) {
            failed(b, HUB_FAULT_RANGE, true);
            return;
        }
        value = (1.0 / inverse - 273.15) * 1000 + hub_get_i32(cal + HUB_NTC_OFFSET_MC);
    }
    hub_put_u32(b + HUB_ANALOG_VALUE, (uint32_t)(int32_t)lround(value));
    completed(r, slot, now);
}

void registers_adc_status(registers_t *r, uint8_t responses)
{
    r->status[HUB_STATUS_ADC] = HUB_POLL_DONE | responses;
}

static void restart_window(registers_t *r, unsigned i, uint64_t now)
{
    window_t *w = &r->windows[i];
    w->start_ms = now;
    w->edges = 0;
    bool powered = r->outputs & HUB_METER_ON;
    uint8_t fault = powered ? 0 : HUB_FAULT_POWER_OFF;
    if (!hub_get_u32(r->active.flow[i])) fault |= HUB_FAULT_UNCALIBRATED;
    failed(r->live[HUB_FLOW + i], fault, powered);
}

// Call before every write to account for edges under the previous calibration.
void registers_flow(registers_t *r, unsigned i, uint32_t counter, uint64_t now)
{
    window_t *w = &r->windows[i];
    uint32_t delta = counter - w->last_count;
    w->last_count = counter;
    if (!(r->outputs & HUB_METER_ON)) return;
    uint8_t *b = r->live[HUB_FLOW + i];
    hub_put_u64(b + HUB_PULSES, hub_get_u64(b + HUB_PULSES) + delta);
    uint32_t factor = hub_get_u32(r->active.flow[i]);
    if (!factor) return;
    if (delta) {
        double ul = w->fraction_ul + delta * 1e9 / factor;
        uint64_t whole = (uint64_t)ul;
        w->fraction_ul = ul - whole;
        hub_put_u64(b + HUB_VOLUME_UL, hub_get_u64(b + HUB_VOLUME_UL) + whole);
        w->edges += delta;
    }
    uint64_t elapsed = now - w->start_ms;
    if (elapsed < hub_get_u32(r->active.intervals + HUB_FLOW_MS)) return;
    double rate = w->edges * 6e10 / factor / elapsed;
    if (rate > UINT32_MAX || elapsed > UINT32_MAX) {
        failed(b, HUB_FAULT_RANGE, true);
    } else {
        hub_put_u32(b + HUB_RATE_ML_MIN, (uint32_t)(rate + 0.5));
        hub_put_u32(b + HUB_WINDOW_MS, (uint32_t)elapsed);
        completed(r, HUB_FLOW + i, now);
    }
    w->edges = 0;
    w->start_ms = now;
}

void registers_init(registers_t *r, uint64_t session, const settings_t *saved)
{
    memset(r, 0, sizeof(*r));
    if (saved && valid_settings(saved)) r->active = *saved;
    else defaults(&r->active);
    r->saved = r->active;
    r->status[HUB_STATUS_MAJOR] = HUB_VERSION_MAJOR;
    r->status[HUB_STATUS_MINOR] = HUB_VERSION_MINOR;
    hub_put_u64(r->status + HUB_STATUS_SESSION, session ? session : 1);
    for (unsigned i = 0; i < HUB_FLOW_COUNT; ++i) restart_window(r, i, 0);
}

static uint32_t age_ms(const registers_t *r, unsigned slot, uint64_t now)
{
    if (!(r->live[slot][HUB_FLAG_OFFSET] & HUB_HAS_VALUE)) return UINT32_MAX;
    uint64_t age = now - r->good_ms[slot];
    return age >= UINT32_MAX ? UINT32_MAX - 1 : (uint32_t)age;
}

static bool stale(const registers_t *r, unsigned slot, uint64_t now)
{
    unsigned offset = slot >= HUB_FLOW && slot < HUB_ADC ? HUB_FLOW_MS : HUB_TEMPERATURE_MS;
    return age_ms(r, slot, now) >= 2 * hub_get_u32(r->active.intervals + offset);
}

static void live_read(const registers_t *r, unsigned slot, uint64_t now, block_t out)
{
    memcpy(out, r->live[slot], HUB_BLOCK_BYTES);
    if (slot == HUB_META) {
        hub_put_u64(out + HUB_META_SESSION, hub_get_u64(r->status + HUB_STATUS_SESSION));
        hub_put_u64(out + HUB_META_TIME_MS, now);
        out[HUB_META_ADC] = r->status[HUB_STATUS_ADC];
        out[HUB_META_OUTPUTS] = r->outputs;
    } else {
        hub_put_u32(out + HUB_AGE_MS, age_ms(r, slot, now));
        if (stale(r, slot, now)) out[HUB_FLAG_OFFSET] |= HUB_STALE;
    }
}

void registers_read(const registers_t *r, uint8_t reg, uint64_t now, block_t out)
{
    if (!hub_readable(reg)) {
        memset(out, 0xff, HUB_BLOCK_BYTES);
    } else if (reg == HUB_REG_STATUS) {
        memcpy(out, r->status, HUB_BLOCK_BYTES);
        out[HUB_STATUS_ADC] |= r->owner;
        hub_put_u64(out + HUB_STATUS_UPTIME_MS, now);
        uint16_t mask = 0;
        for (unsigned slot = 1; slot < BANK_SIZE; ++slot)
            if (stale(r, slot, now)) mask |= 1u << (slot - 1);
        hub_put_u16(out + HUB_STATUS_STALE, mask);
    } else if (reg < HUB_REG_SNAPSHOT) {
        live_read(r, reg - HUB_REG_LIVE, now, out);
    } else if (reg < HUB_REG_INTERVALS) {
        memcpy(out, r->snapshot[reg - HUB_REG_SNAPSHOT], HUB_BLOCK_BYTES);
    } else {
        memset(out, 0, HUB_BLOCK_BYTES);
        if (reg == HUB_REG_OUTPUTS) out[0] = r->outputs;
        else memcpy(out, (const uint8_t *)&r->active + setting_offset(reg), hub_write_size(reg));
    }
}

static void capture(registers_t *r, uint8_t source, uint64_t now)
{
    block_t *bank = source == HUB_LOCK_BLE ? r->ble_snapshot : r->snapshot;
    uint8_t *field = (source == HUB_LOCK_BLE ? r->ble_status : r->status) + HUB_STATUS_SNAPSHOT_ID;
    uint32_t id = hub_get_u32(field) + 1;
    if (!id) id = 1;
    for (unsigned slot = 0; slot < BANK_SIZE; ++slot)
        live_read(r, slot, now, bank[slot]);
    hub_put_u32(bank[HUB_META] + HUB_META_ID, id);
    hub_put_u32(field, id);
}

static void set_active(registers_t *r, const settings_t *next, uint64_t now)
{
    settings_t previous = r->active;
    r->active = *next;
    for (unsigned i = 0; i < HUB_FLOW_COUNT; ++i)
        if (memcmp(previous.flow[i], next->flow[i], 4)) restart_window(r, i, now);
    r->status[HUB_STATUS_DIRTY] = memcmp(next, &r->saved, sizeof(*next)) != 0;
}

static void rollback(registers_t *r, uint64_t now)
{
    set_active(r, &r->before_edit, now);
    r->owner = 0;
}

void registers_expire(registers_t *r, uint64_t now, bool ble_disconnected)
{
    if (r->owner && (now >= r->deadline_ms || (ble_disconnected && r->owner == HUB_LOCK_BLE)))
        rollback(r, now);
    if (ble_disconnected) {
        memset(r->ble_snapshot, 0, sizeof(r->ble_snapshot));
        memset(r->ble_status, 0, sizeof(r->ble_status));
    }
}

static uint8_t apply(registers_t *r, uint8_t source, uint8_t reg, const uint8_t *p, size_t length,
                     uint64_t now, bool (*persist)(const settings_t *))
{
    unsigned size = hub_write_size(reg);
    if (!size) return hub_readable(reg) ? HUB_READ_ONLY : HUB_BAD_REGISTER;
    if (length != size) return HUB_BAD_LENGTH;
    bool independent = reg == HUB_REG_OUTPUTS ||
        (reg == HUB_REG_COMMAND && (*p == HUB_CMD_CAPTURE || *p == HUB_CMD_RESET_TOTALS));
    if (!independent && r->owner && r->owner != source) return HUB_LOCKED;
    settings_t next = r->active;
    if (reg == HUB_REG_COMMAND) {
        switch (*p) {
        case HUB_CMD_CAPTURE:
            capture(r, source, now);
            return HUB_OK;
        case HUB_CMD_RENEW:
            if (!r->owner) return HUB_NO_LOCK;
            r->deadline_ms = now + HUB_LOCK_MS;
            return HUB_OK;
        case HUB_CMD_CANCEL:
            if (!r->owner) return HUB_NO_LOCK;
            rollback(r, now);
            return HUB_OK;
        case HUB_CMD_SAVE:
            if (!r->owner) return HUB_NO_LOCK;
            if (!persist || !persist(&r->active)) return HUB_SAVE_FAILED;
            r->saved = r->active;
            r->owner = 0;
            r->status[HUB_STATUS_DIRTY] = 0;
            return HUB_OK;
        case HUB_CMD_RESET_TOTALS: {
            uint64_t id = hub_get_u64(r->status + HUB_STATUS_SESSION) + 1;
            hub_put_u64(r->status + HUB_STATUS_SESSION, id ? id : 1);
            for (unsigned i = 0; i < HUB_FLOW_COUNT; ++i) {
                memset(r->live[HUB_FLOW + i], 0, HUB_BLOCK_BYTES);
                r->windows[i].fraction_ul = 0;
                restart_window(r, i, now);
            }
            return HUB_OK;
        }
        case HUB_CMD_DEFAULTS:
            defaults(&next);
            break;
        default:
            return HUB_BAD_VALUE;
        }
    } else if (reg == HUB_REG_OUTPUTS) {
        if (*p & ~(HUB_METER_ON | HUB_LED_A_ON | HUB_LED_B_ON)) return HUB_BAD_VALUE;
        bool changed = (r->outputs ^ *p) & HUB_METER_ON;
        r->outputs = *p;
        if (changed)
            for (unsigned i = 0; i < HUB_FLOW_COUNT; ++i) restart_window(r, i, now);
        return HUB_OK;
    } else {
        memcpy((uint8_t *)&next + setting_offset(reg), p, size);
        if (!valid_settings(&next)) return HUB_BAD_VALUE;
    }
    if (!r->owner) r->before_edit = r->active;
    r->owner = source;
    r->deadline_ms = now + HUB_LOCK_MS;
    set_active(r, &next, now);
    return HUB_OK;
}

static void write_from(registers_t *r, uint8_t source, uint8_t reg, const uint8_t *payload,
                       size_t length, uint64_t now, bool (*persist)(const settings_t *))
{
    registers_expire(r, now, false);
    uint8_t *status = source == HUB_LOCK_BLE ? r->ble_status : r->status;
    status[HUB_STATUS_RESULT] = apply(r, source, reg, payload, length, now, persist);
    status[HUB_STATUS_LAST_REG] = reg;
    uint8_t *seq = status + HUB_STATUS_WRITE_SEQ;
    hub_put_u32(seq, hub_get_u32(seq) + 1);
}

void registers_write(registers_t *r, uint8_t reg, const uint8_t *payload, size_t length,
                     uint64_t now, bool (*persist)(const settings_t *))
{
    write_from(r, HUB_LOCK_I2C, reg, payload, length, now, persist);
}

void registers_ble_write(registers_t *r, uint8_t reg, const uint8_t *payload, size_t length,
                         uint64_t now, bool (*persist)(const settings_t *))
{
    write_from(r, HUB_LOCK_BLE, reg, payload, length, now, persist);
}
