#pragma once

#include <stdbool.h>
#include <stddef.h>
#include "hub_protocol.h"

typedef uint8_t block_t[HUB_BLOCK_BYTES];

// Versioned NVS blob. Each entry uses the corresponding wire format.
typedef struct {
    uint8_t intervals[8];
    uint8_t ntc[HUB_NTC_COUNT][12];
    uint8_t flow[HUB_FLOW_COUNT][4];
    uint8_t adc[HUB_ADC_COUNT][8];
} settings_t;

enum { BANK_SIZE = HUB_ADC + HUB_ADC_COUNT };

typedef struct {
    uint32_t last_count;
    uint64_t start_ms, edges;
    double fraction_ul;
} window_t;

typedef struct {
    settings_t active, saved;
    settings_t before_edit;
    uint64_t deadline_ms;
    uint8_t owner;
    block_t ble_status, ble_snapshot[BANK_SIZE];
    uint8_t outputs;
    block_t status, live[BANK_SIZE], snapshot[BANK_SIZE];
    uint64_t good_ms[BANK_SIZE];
    window_t windows[HUB_FLOW_COUNT];
} registers_t;

void registers_init(registers_t *r, uint64_t session, const settings_t *saved);
void registers_read(const registers_t *r, uint8_t reg, uint64_t now, block_t out);
void registers_write(registers_t *r, uint8_t reg, const uint8_t *payload, size_t length,
                     uint64_t now, bool (*persist)(const settings_t *));
void registers_analog(registers_t *r, unsigned slot, int raw, bool ok, uint64_t now);
void registers_flow(registers_t *r, unsigned index, uint32_t counter, uint64_t now);
void registers_adc_status(registers_t *r, uint8_t responses);
void registers_expire(registers_t *r, uint64_t now, bool ble_disconnected);
void registers_ble_write(registers_t *r, uint8_t reg, const uint8_t *payload, size_t length,
                         uint64_t now, bool (*persist)(const settings_t *));
