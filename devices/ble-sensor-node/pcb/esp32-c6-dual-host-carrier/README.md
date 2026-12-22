# ESP32-C6 dual-host sensor carrier

Open the [project](esp32-c6-dual-host-carrier.kicad_pro) in KiCad 10. This routed revision uses the existing [FeatherWing sensor circuitry](../esp32-c6-featherwing/requirements.md) and accepts one ESP32-C6 host at a time, either the SparkFun Thing Plus DEV-22924 or DFRobot FireBeetle 2 DFR1075. Physical stack fit and bring-up are pending.

## Side-entry connector bank

The 43.06 × 70.43 mm carrier places all external connections along the same long edge. From the antenna end toward the USB end they are J2 (analog 0), J3 (analog 1), J4 (analog 2), J5 (analog 3), J1 (flow/power), J9 (wake button), and J11 (Qwiic). The host headers retain their original pad registration and all seven mounting holes.

J1 uses the three-position side-entry JST XH S3B-XH-A (JLCPCB C157928). J2–J5 use the two-position S2B-XH-A (C157931). The existing XH mating harnesses remain compatible. J9 uses a two-position 2.54 mm right-angle header (C2905424). J11 stays a right-angle Qwiic connector. The J8 calibration shunt remains vertical so it can be configured by hand.

[JST two-pin C157931](https://jlcpcb.com/partdetail/JST-S2B_XH_A_LF_SN/C157931) · [JST three-pin C157928](https://jlcpcb.com/partdetail/Jst-S3B_XH_A_LF_SN/C157928) · [Wake header C2905424](https://jlcpcb.com/partdetail/3175212-KH_2_54PH90_1X2P_L138/C2905424)

## Optional enclosure-mounted OLED

Connect the 0.96-inch, 128×64 I²C OLED module separately through J11 using the Qwiic-to-header cable specified in the [device BOM](../../BOM.md). The four-pin OLED module includes its controller and supporting circuitry. Mount it behind the enclosure window so it does not obstruct the carrier stack or external connectors. Verify the display pin order and the standby current. The OLED shares the 3.3 V supply and I²C bus with the ADS1015, with typical OLED address 0x3C.

## Header map

See the [host alignment graphic](host-alignment.svg) for an overlay of the header rows and mounting holes, and the [host board reference drawings](../../README.md#host-board-reference-drawings) for the manufacturers' pinouts and dimensions.

The schematic includes both header pinouts as embedded reference images on the right of the sheet. In the PCB editor, the matching dimension drawings are embedded to the right of the board on `User.Drawings` (`Dwgs.User`). They are outside the fabrication outline.

J7 is shared. J6 belongs to the Thing Plus, and J10 belongs to the FireBeetle. J6 and J7 use the original Wing connector numbering, with pin 1 at the antenna end. SparkFun numbers the entire Thing Plus footprint as J1: carrier J6.1-12 correspond to SparkFun J1.1-12, and carrier J7.1-16 correspond to SparkFun J1.13-28. Counting the 16-pin row from the USB end reverses the carrier numbering (position 1 is J7.16). J10 follows DFRobot P1 numbering, with pin 1 at the USB end. The provisional layout uses 2.54 mm pitch, 20.32 mm from J7 to J6, and 22.86 mm from J7 to J10. Confirm the FireBeetle row spacing and longitudinal offset on the intended board revision. [SparkFun CAD](https://github.com/sparkfun/SparkFun_Thing_Plus_ESP32_C6/tree/main/Hardware) · [DFRobot pinout and mechanical files](https://wiki.dfrobot.com/dfr1075/)

Fit J7 and the row for the selected host. Hand-solder J6 for the Thing Plus or J10 for the FireBeetle. The two dedicated rows are mutually exclusive because their plastic bodies have overlapping assembly courtyards. The [project design rule](esp32-c6-dual-host-carrier.kicad_dru) permits only that courtyard overlap and keeps electrical and drill clearances active. For J10, trim one position from the 15-position XUNPU header before soldering. [J10 JLCPCB part C7501589](https://jlcpcb.com/partdetail/XUNPU-PH2_54_0115PZD/C7501589)

| Carrier function | Thing Plus | FireBeetle 2 |
| --- | --- | --- |
| 3.3 V and ground | J7.15 and J7.13 | J7.15 and J7.13 (P2 positions 2 and 4) |
| I²C SDA and SCL | J6.1 and J6.2 (GPIO6/7) | J10.12 and J10.13 (GPIO6/7) |
| Switched 5 V enable | J7.9 (GPIO3) | J10.8 (GPIO3) |
| Flow pulse | J7.10 (GPIO2) | J10.9 (GPIO2) |
| Wake button | J7.11 (GPIO1) | J7.4 (P2 position 13, GPIO1) |
| Converter source | J6.10 USB and J6.12 battery | J10.2 regulated 3.3 V through D5 |

### Pin-selection rationale

GPIO0–GPIO7 on the ESP32-C6 support the low-power GPIO domain. This allows wakeup, sensing, and selected output control while the main CPU is asleep. GPIO1, GPIO2 and GPIO3 are available low-power pins on both hosts, and the carrier uses the same firmware GPIO numbers for either host. The selected GPIOs also avoid the ESP32-C6 boot-strapping pins. GPIO1 and GPIO2 could be interchanged in a different board design because both support low-power GPIO input. [ESP32-C6 GPIO documentation](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/peripherals/gpio.html)

| Signal | ESP32-C6 GPIO | Reason for assignment |
| --- | --- | --- |
| Wake button | GPIO1 (A1 on Thing Plus) | Supports active-low EXT1 deep-sleep wakeup. R15 provides the external 3.3 V pull-up, and the momentary switch grounds the input. Other GPIOs from 0–7 can also be used for EXT1. |
| Flow pulse | GPIO2 (A2 on Thing Plus) | Can route the conditioned pulse signal to the normal PCNT hardware peripheral while the main system is active. The LP GPIO interrupt capability also allows an LP-core program to count pulses while the main CPU is in deep sleep. GPIO2 is a suitable configurable input for these functions. |
| Switched 5 V enable | GPIO3 (A3 on Thing Plus) | Supports low-power output control, allowing the LP core to enable the external sensor supply when needed. R5 keeps the converter enable low during reset or when the selection jumper is open. |
| I²C SDA | GPIO6 | Fixed LP I²C data pin and the Thing Plus onboard Qwiic and fuel-gauge data signal. The ADS1015 and external Qwiic peripherals share this bus. |
| I²C SCL | GPIO7 | Fixed LP I²C clock pin and the Thing Plus onboard Qwiic and fuel-gauge clock signal. |

Use active-low EXT1 wakeup on GPIO1, debounce the momentary switch, and wait for its release before returning to sleep. The 3.3 V rail must remain powered for the button to wake the host. [ESP-IDF external wakeup](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/system/sleep_modes.html#external-wakeup-ext1)

During active operation, PCNT can count flow pulses without continuous CPU polling. For deep-sleep operation, implement pulse counting using LP-core GPIO interrupts and retain the accumulated count in LP memory. Configure the LP core and GPIO3 output state so the flow sensor remains powered during every intended counting interval. Validate the pulse count and total power consumption during deep sleep at the actual sensor pulse rate. [ESP-IDF PCNT](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/peripherals/pcnt.html) · [ESP-IDF LP-core pulse-counting example](https://github.com/espressif/esp-idf/tree/v6.0/examples/system/ulp/lp_core/gpio_intr_pulse_counter) · [SparkFun hardware overview](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/hardware_overview/#pinout-qwiic-connector)

The Thing Plus SPI and UART pins remain unused by the carrier. Some of those pins already serve the host's microSD socket, fuel gauge or LEDs. The FireBeetle's default Arduino I²C pins are GPIO19/20, so explicitly configure GPIO6/7 for this carrier.

### Complete host header pin map

The tables below use the **carrier's KiCad reference and pad number** as the physical PCB pin. Host pin numbers refer to SparkFun's J1 and DFRobot's P1/P2 in their published CAD. GPIO numbers are the ESP32-C6 firmware pin numbers. The host U1 pad is the physical pad of the ESP32-C6-WROOM-1 module on the Thing Plus or the ESP32-C6FH4 chip on the FireBeetle. The power and ground contacts connect to board rails, so they have no single GPIO.

The shared row J7 aligns Thing Plus J1.13–28 with FireBeetle P2.16–1. The FireBeetle's two additional antenna-end contacts P2.17–18 have no mating carrier pads.

#### Shared row J7

| Carrier PCB pin | Carrier PCB net / function | Thing Plus J1 pin | Thing Plus label / GPIO | Thing Plus U1 pad | FireBeetle P2 pin | FireBeetle label / GPIO | FireBeetle U1 pad |
| --- | --- | ---: | --- | ---: | ---: | --- | ---: |
| J7.1 | NC | 13 | BOOT / GPIO9 | 15 | 16 | D2 / GPIO8 | 14 |
| J7.2 | NC | 14 | TX / GPIO16 | 25 | 15 | D3 / GPIO14 | 18 |
| J7.3 | NC | 15 | RX / GPIO17 | 24 | 14 | NC | — |
| J7.4 | FB_WAKE_N → JP3.3 | 16 | POCI / GPIO21 | 19 | 13 | D6 / GPIO1 | 7 |
| J7.5 | NC | 17 | PICO / GPIO20 | 18 | 12 | D7 / GPIO18 | 23 |
| J7.6 | NC | 18 | SCK / GPIO19 | 17 | 11 | BOOT / GPIO9 | 15 |
| J7.7 | NC | 19 | A5 / GPIO5 | 5 | 10 | SDA / GPIO19 | 24 |
| J7.8 | NC | 20 | A4 / GPIO4 | 4 | 9 | SCL / GPIO20 | 25 |
| J7.9 | TP_5V_EN → JP1.1 | 21 | A3 / GPIO3 | 26 | 8 | MISO / GPIO21 | 26 |
| J7.10 | TP_FLOW_PULSE → JP2.1 | 22 | A2 / GPIO2 | 27 | 7 | MOSI / GPIO22 | 27 |
| J7.11 | TP_WAKE_N → JP3.1 | 23 | A1 / GPIO1 | 9 | 6 | SCK / GPIO23 | 28 |
| J7.12 | NC | 24 | A0 / GPIO0 | 8 | 5 | NC | — |
| J7.13 | GND | 25 | GND | — | 4 | GND | — |
| J7.14 | NC | 26 | RGB / AREF / NC | — | 3 | NC | — |
| J7.15 | +3V3 | 27 | 3V3 | — | 2 | 3V3 | — |
| J7.16 | NC | 28 | RST / CHIP_PU | 3 | 1 | RST / CHIP_PU | 4 |
| — | No carrier pad | — | — | — | 17 | TX / GPIO16 | 21 |
| — | No carrier pad | — | — | — | 18 | RX / GPIO17 | 22 |

NC in the carrier column means the contact is electrically unused by the carrier. J7.4, J7.9, J7.10 and J7.11 are isolated from the carrier function whenever their corresponding solder jumper side is open. On the Thing Plus, the RGB/AREF contact connects to the onboard RGB LED data output only if the RGB solder jumper is closed.

#### Thing Plus dedicated row J6

| Carrier PCB pin | Carrier PCB net / function | Thing Plus J1 pin | Thing Plus label / GPIO | Thing Plus U1 pad |
| --- | --- | ---: | --- | ---: |
| J6.1 | I2C_SDA | 1 | SDA / GPIO6 | 6 |
| J6.2 | I2C_SCL | 2 | SCL / GPIO7 | 7 |
| J6.3 | NC | 3 | GPIO15 | 23 |
| J6.4 | NC | 4 | GPIO23 | 21 |
| J6.5 | NC | 5 | GPIO8 | 10 |
| J6.6 | NC | 6 | GPIO10 | 11 |
| J6.7 | NC | 7 | GPIO11 | 12 |
| J6.8 | NC | 8 | GPIO22 | 20 |
| J6.9 | NC | 9 | GPIO18 | 16 |
| J6.10 | V_USB → D2.2 | 10 | VUSB | — |
| J6.11 | NC | 11 | EN (regulator enable) | — |
| J6.12 | V_BATT → D1.2 | 12 | VBAT | — |

#### FireBeetle dedicated row J10

| Carrier PCB pin | Carrier PCB net / function | FireBeetle P1 pin | FireBeetle label / GPIO | FireBeetle U1 pad |
| --- | --- | ---: | --- | ---: |
| J10.1 | NC | 1 | VIN | — |
| J10.2 | FB_3V3 → D5.2 | 2 | 3V3 | — |
| J10.3 | NC | 3 | GND | — |
| J10.4 | NC | 4 | SCL / GPIO20 | 25 |
| J10.5 | NC | 5 | SDA / GPIO19 | 24 |
| J10.6 | NC | 6 | A4 / LP_TX / GPIO5 | 11 |
| J10.7 | NC | 7 | A3 / LP_RX / GPIO4 | 10 |
| J10.8 | FB_5V_EN → JP1.3 | 8 | A2 / GPIO3 | 9 |
| J10.9 | FB_FLOW_PULSE → JP2.3 | 9 | A1 / GPIO2 | 8 |
| J10.10 | NC | 10 | NC | — |
| J10.11 | NC | 11 | D13 / GPIO15 | 19 |
| J10.12 | I2C_SDA | 12 | LP_SDA / GPIO6 | 12 |
| J10.13 | I2C_SCL | 13 | LP_SCL / GPIO7 | 13 |
| J10.14 | NC | 14 | NC | — |

The FireBeetle carrier uses GPIO6/7 for the shared I²C bus. The host's default Arduino SDA/SCL pins (GPIO19/20) are unused by the carrier.

The manufacturer reference files are [SparkFun DEV-22924 Eagle PCB](https://github.com/sparkfun/SparkFun_Thing_Plus_ESP32_C6/blob/main/Hardware/Thing_Plus_ESP32_C6.brd), [SparkFun schematic](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/assets/board_files/Thing_Plus_ESP32_C6.pdf), [DFRobot DFR1075 pinout](https://wiki.dfrobot.com/dfr1075/#pinout), and [DFRobot DFR1075 V1.1 schematic](https://dfimg.dfrobot.com/5d57611a3416442fa39bffca/wiki/bed69691f668193cd504fca7d44d4dd1.pdf). The carrier nets and component pads are from the [routed PCB](esp32-c6-dual-host-carrier.kicad_pcb). Host labels in these tables follow the manufacturers' documents. Some unused J6 schematic symbol names are inherited from the original Wing and differ from the Thing Plus labels. The physical pad numbers and wiring determine the mapping.

### Sensor and peripheral connector map

| Carrier PCB pin | PCB signal | Carrier circuit / destination | Thing Plus function | FireBeetle function |
| --- | --- | --- | --- | --- |
| J1.1 | SW_5V | U2.6 switched 5 V | GPIO3 enables supply via J7.9/JP1 | GPIO3 enables supply via J10.8/JP1 |
| J1.2 | GND | Ground | GND | GND |
| J1.3 | FLOW_PULSE_RAW | R12 divider and protection → U3.2 → U3.4 → JP2.2 | GPIO2 via J7.10 | GPIO2 via J10.9 |
| J2.1 | AIN0_IN | R8 → ADS1015 U1.4 (AIN0) | I²C GPIO6/7 | I²C GPIO6/7 |
| J2.2 | GND | Ground | GND | GND |
| J3.1 | AIN1_IN | R9 → ADS1015 U1.5 (AIN1) | I²C GPIO6/7 | I²C GPIO6/7 |
| J3.2 | GND | Ground | GND | GND |
| J4.1 | AIN2_IN | R10 → ADS1015 U1.6 (AIN2) | I²C GPIO6/7 | I²C GPIO6/7 |
| J4.2 | GND | Ground | GND | GND |
| J5.1 | AIN3_IN | J8.3 → J8.2 → R11 → ADS1015 U1.7 (AIN3), with J8 shunt 2–3 | I²C GPIO6/7 | I²C GPIO6/7 |
| J5.2 | GND | Ground | GND | GND |
| J8.1 | +3V3 | ADC rail-sense source | 3V3 | 3V3 |
| J8.2 | AIN3_SEL | R11 → ADS1015 U1.7 | I²C GPIO6/7 | I²C GPIO6/7 |
| J8.3 | AIN3_IN | J5.1 analog source | I²C GPIO6/7 | I²C GPIO6/7 |
| J9.1 | WAKE_BTN_RAW | R16 → WAKE_BTN_N → JP3.2 | GPIO1 via J7.11 | GPIO1 via J7.4 |
| J9.2 | GND | Ground | GND | GND |
| J11.1 | GND | Qwiic black wire | GND | GND |
| J11.2 | +3V3 | Qwiic red wire | 3V3 | 3V3 |
| J11.3 | I2C_SDA | Qwiic blue wire / ADS1015 U1.9 | GPIO6 via J6.1 | GPIO6 via J10.12 |
| J11.4 | I2C_SCL | Qwiic yellow wire / ADS1015 U1.10 | GPIO7 via J6.2 | GPIO7 via J10.13 |

For firmware, the mapping is identical for both hosts when all three solder jumpers select the fitted host. Use GPIO3 for the switched 5 V enable, GPIO2 for the conditioned flow pulses, GPIO1 for the active-low wake button, and GPIO6/GPIO7 for I²C SDA/SCL. Temperature channels are ADC inputs 0–3 on the ADS1015, with I²C address 0x48 and J8 selecting the use of channel 3. Configure the FireBeetle I²C pins explicitly.

## Solder jumper setup

Use full socket strips on the host. JP1–JP3 are between the side-entry connector bank and the host header rows, marked `EN`, `PULSE`, and `WAKE`. The board is fabricated with all three jumpers open. With power disconnected, bridge **1–2 toward `TP` on all three for Thing Plus**, or **2–3 toward `FB` on all three for FireBeetle**. Bridge one side of each jumper.

| Jumper | Pad 1 · TP | Pad 2 · Carrier | Pad 3 · FB |
| --- | --- | --- | --- |
| JP1 | J7.9 | Switched 5 V enable | J10.8 |
| JP2 | J7.10 | Flow pulse | J10.9 |
| JP3 | J7.11 | Wake button | J7.4 |

With the host unplugged, verify continuity from each center pad to its selected pad and isolation from the opposite pad. The converter enable stays low when JP1 is open. Host selection leaves the I²C pin assignments and automatic converter power-source selection intact.

The FireBeetle VIN header contact is left open. D5 isolates the dedicated FireBeetle converter input from the existing USB and battery branches. The shared 3.3 V rail powers the ADC, pulse buffer, and J11 Qwiic. [J11 JLCPCB part C160404](https://jlcpcb.com/partdetail/JST-SM04B_SRSS_TB_LF_SN/C160404)

R17 and R18 provide 4.7 kΩ pull-ups on the GPIO6/7 I²C bus. The FireBeetle has no onboard pull-ups on these pins. The Thing Plus has 2.2 kΩ onboard pull-ups enabled by default, so fitting both sets gives about 1.5 kΩ per line before any Qwiic device is attached. Check sink current and rise time with the intended display connected. [FireBeetle schematic](https://dfimg.dfrobot.com/5d57611a3416442fa39bffca/wiki/bed69691f668193cd504fca7d44d4dd1.pdf) · [SparkFun pull-ups](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/print_view/#solder-jumpers)

## Mounting

| Host | Carrier holes | Centers (mm) | Drill |
| --- | --- | --- | --- |
| Thing Plus, USB end | H1, H2 | (102.54, 155.88), (120.32, 155.88) | 3.2 mm |
| Thing Plus, antenna end | H5, H6 | (102.54, 102.54), (120.32, 102.54) | 3.2 mm |
| FireBeetle 2, antenna end | H3, H4 | (99.16, 97.77), (121.16, 97.77) | 2.2 mm |
| FireBeetle 2, USB end, left | H7 | (99.16, 154.37) | 2.2 mm |

All four Thing Plus drill positions align with the 17.78 × 53.34 mm mounting pattern. The ESP32-C6 module obstructs the antenna-end mounting holes on the SparkFun host, so H5 and H6 are available for carrier mounting where the assembled stack permits. [SparkFun board dimensions](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/hardware_overview/#board-dimensions) · [SparkFun board CAD](https://github.com/sparkfun/SparkFun_Thing_Plus_ESP32_C6/blob/main/Hardware/Thing_Plus_ESP32_C6.brd)

The three FireBeetle holes follow the 22.00 × 56.60 mm mounting pattern in the DFR1075 V1.1 drawing. H7 retains the specified narrow M2 head or spacer with outer diameter no greater than 3.5 mm. The fourth FireBeetle drill would intersect H2. Install hardware for the selected host only. [DFRobot mechanical drawing](https://dfimg.dfrobot.com/wiki/20576/DFR1075_firebeetle-esp32-c6-microcontroller_dimension_v1.pdf)

The rectangular carrier is 43.06 × 70.43 mm with four 2.54 mm corner radii. All external harness connectors face outward from the same straight side edge. The enlarged antenna keepout extends to the antenna-end PCB edge on both copper layers and excludes copper pours, tracks, vias and electrical pads. The nonplated mounting drills are permitted because they introduce no copper. The courtyard rules permit overlap between alternative mounting hardware and the margin between J8 and R17. H7 retains its narrow M2 screw specification. Verify the physical stack and hardware before fabrication.

## Before fabrication

- Verify the pin locations and jumper settings on both physical stacks, including antenna clearance and access to the USB and Qwiic plugs.
- Check the screws and standoffs against the enclosure, radio antenna, and nearby cables on each assembled stack.
- Generate and review the fabrication and assembly exports for the selected host configuration.
- Confirm 5 V stays off during reset on both hosts. Test the converter on USB alone and at low battery while starting the meter and transmitting over BLE. Verify I²C, flow pulse counting, and wake from deep sleep on both hosts.
