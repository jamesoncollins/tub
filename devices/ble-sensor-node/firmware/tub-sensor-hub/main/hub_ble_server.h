#pragma once
#include "registers.h"
#include "hub_ble.h"

void hub_ble_start(void);
bool hub_ble_submit(const uint8_t *frame, size_t size);
void hub_ble_disconnected(void);
bool hub_ble_copy(registers_t *copy, uint64_t *now);
typedef struct {
    uint16_t id;
    uint8_t *bytes;
    size_t length;
} hub_ble_value_t;

bool hub_ble_authorized(uint16_t id, bool encrypted, bool authenticated);
bool hub_ble_read(hub_ble_value_t *value, uint16_t offset, const registers_t *copy, uint64_t now);
