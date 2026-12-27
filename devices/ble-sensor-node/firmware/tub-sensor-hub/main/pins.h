#pragma once
#include "driver/gpio.h"
#include "soc/soc_caps.h"

// Rev B with JP36/37 marked LED A/B. Numbers are ESP32-C6 GPIOs.
enum {
    SENSOR_SDA = 6, SENSOR_SCL = 7, FLOW1 = 2, METER_EN = 3, WAKE_N = 1,
#ifdef HUB_THING_PLUS
    PANEL_SDA = 5, PANEL_SCL = 4, FLOW2 = 10, FLOW3 = 0,
    LED_A_N = 15, LED_B_N = 8,
#else
    PANEL_SDA = 19, PANEL_SCL = 20, FLOW2 = 5, FLOW3 = 4,
    LED_A_N = 14, LED_B_N = 18,
#endif
};

#define PIN(n) (1ULL << (n))
#define INPUTS (PIN(FLOW1) | PIN(FLOW2) | PIN(FLOW3) | PIN(WAKE_N))
#define OUTPUTS (PIN(LED_A_N) | PIN(LED_B_N) | PIN(METER_EN))
#define BUSES (PIN(SENSOR_SDA) | PIN(SENSOR_SCL) | PIN(PANEL_SDA) | PIN(PANEL_SCL))
#define USED_PINS (INPUTS | OUTPUTS | BUSES)
#define BOOT_USB_UART (PIN(9) | PIN(12) | PIN(13) | PIN(16) | PIN(17))
#ifdef HUB_THING_PLUS
// Gauge shares SDA/SCL. Only its alert line is exclusive.
#define SD_PINS (PIN(18) | PIN(19) | PIN(20) | PIN(21) | PIN(22))
#define RESERVED_PINS (BOOT_USB_UART | SD_PINS | PIN(11) | PIN(23))
#else
// DFR1075 battery sense and onboard LED.
#define RESERVED_PINS (BOOT_USB_UART | PIN(0) | PIN(15))
#endif

_Static_assert(__builtin_popcountll(USED_PINS) == 11, "Duplicate hub GPIO");
_Static_assert(!(USED_PINS & RESERVED_PINS), "Onboard GPIO conflict");
_Static_assert(!(USED_PINS & ~(uint64_t)SOC_GPIO_VALID_GPIO_MASK), "Invalid GPIO");
_Static_assert(!((OUTPUTS | BUSES) & ~(uint64_t)SOC_GPIO_VALID_OUTPUT_GPIO_MASK), "Input-only GPIO");
_Static_assert(SENSOR_SDA == 6 && SENSOR_SCL == 7, "LP I2C pins are fixed");
_Static_assert(SOC_PCNT_UNITS_PER_GROUP >= 3, "Three independent PCNT units required");
