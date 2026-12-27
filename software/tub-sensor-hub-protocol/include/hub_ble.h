#ifndef TUB_HUB_BLE_H
#define TUB_HUB_BLE_H

#include "hub_protocol.h"

/* Replace xxxx in 37c4xxxx-e48b-4824-94f0-f4d6bd2c57ab with the ID below.
 * HUB_BLE_UUID_LE expands to the 16 bytes in NimBLE order. */
#define HUB_BLE_UUID_LE(id) \
    0xab,0x57,0x2c,0xbd,0xd6,0xf4,0xf0,0x94,0x24,0x48,0x8b,0xe4, \
    ((id) & 0xff), ((id) >> 8), 0xc4,0x37

enum {
    HUB_BLE_MONITOR = 0x1000,
    HUB_BLE_STATUS = 0x1001, HUB_BLE_TEMPERATURES = 0x1002,
    HUB_BLE_FLOWS = 0x1003, HUB_BLE_ANALOG = 0x1004, HUB_BLE_ALL = 0x1005,
    HUB_BLE_CONTROL = 0x2000,
    HUB_BLE_SETTINGS = 0x2001, HUB_BLE_OUTPUTS = 0x2002,
    HUB_BLE_WRITE = 0x2003, HUB_BLE_RESULT = 0x2004, HUB_BLE_SNAPSHOT = 0x2005,
    HUB_BLE_SETTINGS_BYTES = 148,
    HUB_BLE_BANK_BYTES = HUB_BLOCK_BYTES * (1 + HUB_NTC_COUNT + HUB_FLOW_COUNT + HUB_ADC_COUNT),
    HUB_BLE_MAX_WRITE = 13,
    HUB_BLE_ATT_BUSY = 0x80
};

#endif
