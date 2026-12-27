# Rev B sensor hub two-host GPIO review

The revised PCB supports FireBeetle 2 C6 and Thing Plus C6. Look for LED A and LED B under JP36 and JP37. Boards labelled SDA and SCL have the earlier pinout. See the [assembly instructions](../devices/ble-sensor-node/pcb/tub-sensor-hub/README.md#assembly-options).

## Allocation

Numbers are ESP32-C6 GPIOs. Keep the USB or battery powered FireBeetle as the factory configuration.

| Function | FireBeetle unchanged | Thing Plus earlier | Thing Plus revised |
|---|---|---|---|
| Private LP I²C SDA / SCL | 6 / 7 | 6 / 7 | 6 / 7 |
| External I²C SDA / SCL | 19 / 20 | 5 / 4 | 5 / 4 |
| Flow 1 / 2 / 3 | 2 / 5 / 4 | 2 / 10 / 18 | 2 / 10 / 0 |
| Meter enable | 3 | 3 | 3 |
| Wake | 1 | 1 | 1 |
| LED A / B | 14 / 18 | 16 / 20 | 15 / 8 |

Use active-low status LEDs on both hosts. Keep the meter enable and all three pulse inputs on the MCU. The [ESP32-C6 datasheet](https://documentation.espressif.com/esp32-c6_datasheet_en.pdf) lists four independent counters. Allocate one PCNT unit per flow channel. The [ESP-IDF I²C guide](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/peripherals/i2c.html) describes the LP controller's master-only limitation. Use it for the ADS1015s and the regular controller as the CrowPanel target. Validate simultaneous operation in the selected IDF release.

## Carrier changes

1. Wire J6.1 and J6.2 directly to private SDA and SCL alongside J10.12 and J10.13. Exactly one of J6 and J10 is populated. Disconnect the former alternate I²C branches at J7.12 and J6.3 before reusing those pads.
2. Remove the U6.4 PULSE3 branch to J6.9. Retain J10.7 and run the other branch to J7.12, which is GPIO0 on SparkFun and NC on [DFRobot V1.1](https://dfimg.dfrobot.com/5d57611a3416442fa39bffca/wiki/bed69691f668193cd504fca7d44d4dd1.pdf) P2.5. Check that NC on the actual host before fitting. Keep this digital trace away from the ADC inputs.
3. Repurpose JP36 and JP37 as the LED A and B selectors. Use the same stock Bridged12 parts and orientation as JP30/32/34. Pad 1 points down to FB, pad 2 is common, pad 3 points up to TP. For A select J7.2 or J6.3. For B select J7.5 or J6.5. Disconnect the old direct J7 LED paths. Replace the SDA/SCL, FB OPEN and alternate host legends. Check clearance around D32/D33 and the new selector outlines.
4. Feed D32/D33 anodes from 3.3 V and sink their cathodes through R82/R83 (22 kΩ) to the respective selector common. Leave D30/D31 alone. Use the Thing Plus GPIO8 pull-up and add a 100 kΩ pull-up on J6.3 for GPIO15. At 3.3 V and 1.8 V LED forward voltage each LED draws about 68 µA when lit, plus 33 µA per asserted 100 kΩ pull-up. Drive high for off. Do not enable internal pull-downs during sleep.
5. Keep JP30/32/34 and JP40 functions unchanged. For Thing Plus cut all five signal selectors 1–2, check isolation, then bridge 2–3. Confirm J7.4 (microSD MISO) is isolated from wake by JP34 and J7.2/J7.5 are isolated from the LEDs. For either USB-powered host leave JP40 and JP4 open. No change to connector positions or mounting holes.

## Thing Plus header inventory

Physical pin order follows the carrier, checked against the [SparkFun schematic](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/assets/board_files/Thing_Plus_ESP32_C6.pdf) and [hardware guide](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/hardware_overview/).

| Carrier | GPIO or contact, in pin order | Proposed use |
|---|---|---|
| J6.1–3 | 6, 7, 15 | LP SDA, LP SCL, LED A |
| J6.4–6 | 23, 8, 10 | Leave RGB data alone, LED B, Flow 2 |
| J6.7–9 | 11, 22, 18 | Reserve fuel alert, SD detect and SD CS |
| J6.10–12 | VUSB, regulator EN, VBAT | Power and enable only |
| J7.1–3 | 9, 16, 17 | BOOT, UART0 TX and RX |
| J7.4–6 | 21, 20, 19 | Reserve SD MISO, MOSI and SCK |
| J7.7–9 | 5, 4, 3 | External SDA, SCL and meter enable |
| J7.10–12 | 2, 1, 0 | Flow 1, wake and Flow 3 |
| J7.13–16 | GND, NC/RGB output, 3V3, reset | No spare MCU GPIO |

GPIO12/13 remain dedicated to native USB. UART0 is electrically available through the existing contacts. A separate accessible UART connector would require additional hardware. Keep console traffic on USB if UART0 carries application data and account for boot ROM output. GPIO0 cannot also serve a 32 kHz crystal in this assignment.

## Constraints and validation

- Leave SparkFun's LP jumper in its factory position. Moving it to GPIO15 would let LED A switch power to the card and RGB LED. GPIO15 high selects USB JTAG when strap selection is enabled. GPIO8 must be high when GPIO9 is low for download mode. Test cold start, reset, BOOT download and USB JTAG with both hosts. GPIO4/5 select SDIO slave timing, not SPI flash boot.
- The FireBeetle V1.1 series resistor R17 (499 Ω) is on GPIO5, Flow 2. The hub's own R17 is a separate SDA pull-up. Avoid competing GDI functions on FireBeetle.
- Keep external R42/R43 unpopulated if the display provides suitable pull-ups. Verify the actual display revision, line voltage, rise times and target address against other devices on the display bus.
- An expander would keep the LEDs off strap pins but adds a device, decoupling, idle current and I²C initialization. Consider one if GPIO15 power gating must be preserved or reset testing fails. Moving meter enable alone leaves two pins to recover and complicates power-up behavior.
- On the prototype, stress all three pulse counters against known counts while writing to SD, exchanging UART data, sampling the ADCs and servicing the display. Verify wake and sleep current. Firmware compilation and bench validation are pending.
