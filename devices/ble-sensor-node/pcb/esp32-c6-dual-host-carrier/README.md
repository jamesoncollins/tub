# ESP32-C6 dual-host sensor carrier

Open the [project](esp32-c6-dual-host-carrier.kicad_pro) in KiCad 10. This routed revision uses the existing [FeatherWing sensor circuitry](../esp32-c6-featherwing/requirements.md) and accepts one ESP32-C6 host at a time, with two header layouts for three boards. Choose SparkFun Thing Plus DEV-22924, [ThingPulse ePulse Feather C6](#thingpulse-epulse-feather-c6) or DFRobot FireBeetle 2 DFR1075. Physical stack fit and bring-up are pending.

## Thing Plus and ePulse assembly

The default build fits J6 and J7 on the back. J10 is marked do not populate (DNP). R14 is also DNP for a driven flow output. Export both the BOM and placement file with **Exclude DNP** enabled. Check that J6 and J7 are present and J10 and R14 are absent before splitting out hand-installed parts. Bridge 1–2 toward TP on JP1, JP2 and JP3 before use.

For a FireBeetle build, omit J6, include J10 in place of J6 and bridge 2–3 toward FB instead. Keep J7 in every build. Never populate both dedicated rows. See the [carrier review and test checklist](../../../../docs/dual-host-review.md).

## Side-entry connector bank

The 43.06 × 70.43 mm carrier places all external connections along the same long edge. From the antenna end toward the USB end they are J2 (analog 0), J3 (analog 1), J4 (analog 2), J5 (analog 3), J1 (flow/power), J9 (wake button), and J11 (Qwiic). The host headers retain their original pad registration and all seven mounting holes.

J1 uses the three-position side-entry JST XH S3B-XH-A (JLCPCB C157928). J2–J5 use the two-position S2B-XH-A (C157931). The existing XH mating harnesses remain compatible. J9 uses a two-position 2.54 mm right-angle header (C2905424). J11 stays a right-angle Qwiic connector. The J8 calibration shunt remains vertical so it can be configured by hand.

[JST two-pin C157931](https://jlcpcb.com/partdetail/JST-S2B_XH_A_LF_SN/C157931) · [JST three-pin C157928](https://jlcpcb.com/partdetail/Jst-S3B_XH_A_LF_SN/C157928) · [Wake header C2905424](https://jlcpcb.com/partdetail/3175212-KH_2_54PH90_1X2P_L138/C2905424)

## Optional enclosure-mounted OLED

Connect the 0.96-inch, 128×64 I²C OLED module separately through J11 using the Qwiic-to-header cable specified in the [device BOM](../../BOM.md). The four-pin OLED module includes its controller and supporting circuitry. Mount it behind the enclosure window so it does not obstruct the carrier stack or external connectors. Verify the display pin order and the standby current. The OLED shares the 3.3 V supply and I²C bus with the ADS1015, with typical OLED address 0x3C.

## Header map

See the [host alignment graphic](host-alignment.svg) for an overlay of the header rows and mounting holes, and the [host board reference drawings](../../README.md#host-board-reference-drawings) for the manufacturers' pinouts and dimensions.

The schematic includes both header pinouts as embedded reference images on the right of the sheet. In the PCB editor, the matching dimension drawings are embedded to the right of the board on `User.Drawings` (`Dwgs.User`). They are outside the fabrication outline.

J7 is shared. J6 fits the Thing Plus and ePulse, and J10 belongs to the FireBeetle. J6 and J7 use the original Wing connector numbering, with pin 1 at the antenna end. SparkFun numbers the entire Thing Plus footprint as J1: carrier J6.1-12 correspond to SparkFun J1.1-12, and carrier J7.1-16 correspond to SparkFun J1.13-28. Counting the 16-pin row from the USB end reverses the carrier numbering (position 1 is J7.16). J10 follows DFRobot P1 numbering, with pin 1 at the USB end. The provisional layout uses 2.54 mm pitch, 20.32 mm from J7 to J6, and 22.86 mm from J7 to J10. Confirm the FireBeetle row spacing and longitudinal offset on the intended board revision. [SparkFun CAD](https://github.com/sparkfun/SparkFun_Thing_Plus_ESP32_C6/tree/main/Hardware) · [DFRobot pinout and mechanical files](https://wiki.dfrobot.com/dfr1075/)

Fit J7 and the row for the selected host. Hand-solder J6 for the Thing Plus or ePulse, or J10 for the FireBeetle. The two dedicated rows are mutually exclusive because their plastic bodies have overlapping assembly courtyards. The [project design rule](esp32-c6-dual-host-carrier.kicad_dru) permits their courtyard overlap and keeps electrical and drill clearances active. For J10, trim one position from the 15-position XUNPU header before soldering. [J10 JLCPCB part C7501589](https://jlcpcb.com/partdetail/XUNPU-PH2_54_0115PZD/C7501589)

| Carrier function | Thing Plus | FireBeetle 2 | ePulse Feather C6 |
| --- | --- | --- | --- |
| 3.3 V and ground | J7.15 and J7.13 | J7.15 and J7.13 (P2 positions 2 and 4) | J7.15 and J7.13 |
| I²C SDA and SCL | J6.1 and J6.2 (GPIO6/7) | J10.12 and J10.13 (GPIO6/7) | J6.1 and J6.2 (GPIO2/3) |
| Switched 5 V enable | J7.9 (GPIO3) | J10.8 (GPIO3) | J7.9 (GPIO5) |
| Flow pulse | J7.10 (GPIO2) | J10.9 (GPIO2) | J7.10 (GPIO0) |
| Wake button | J7.11 (GPIO1) | J7.4 (P2 position 13, GPIO1) | J7.11 (GPIO1) |
| Converter source | J6.10 USB and J6.12 battery | J10.2 regulated 3.3 V through D5 | J6.10 VBUS and J6.12 VBAT |

### ThingPulse ePulse Feather C6

Use the **TP** assembly (J6 and J7 fitted, J10 omitted, JP1–JP3 each bridged 1–2). Select the ePulse firmware pin map above. The carrier net names beginning with `TP_` identify the physical route. For example, `TP_FLOW_PULSE` reaches GPIO0 on the ePulse. The SparkFun firmware settings would drive the ePulse I²C clock as the converter enable.

Checked against the [ThingPulse pinout](https://github.com/ThingPulse/thingpulse-devices/blob/master/epulse-feather-c6/ePulseFeatherC6-Pinout.pdf) and [revision 1.1 schematic](https://github.com/ThingPulse/thingpulse-devices/blob/master/epulse-feather-c6/Schematic-ePulse-Feather-C6.pdf). Header numbering runs in opposite directions on the carrier and ePulse. Verify stack fit, antenna clearance, USB access and battery plug polarity. Use a [protected LiPo](https://thingpulse.com/product/epulse-feather-low-power-esp32-c6/).

- **GPIO5 and reset.** GPIO5 (MTDI) is a strap on every ESP32-C6. Only the ePulse routes it to JP1 here. GPIO4/5 select SDIO slave clock edges at reset. GPIO8/9 select boot mode. This design does not use SDIO slave mode. R5 (100 kΩ) biases U2 EN low while GPIO5 is high impedance. Reserve GPIO5 for enable and disable LP UART TX logging on this pin. Avoid external pad JTAG. See the [ESP32-C6 datasheet](https://documentation.espressif.com/esp32-c6_datasheet_en.pdf).
- **Continuous flow counting.** Keep GPIO5 high throughout counting, including sleep entry and wake. Count one edge per pulse on LP_GPIO0 using LP-core interrupts and retain the total in LP memory. Keep the same counter running across wake transitions to avoid gaps. Disable the external 32 kHz crystal function on GPIO0/1. The [Espressif example](https://github.com/espressif/esp-idf/tree/v6.0/examples/system/ulp/lp_core/gpio_intr_pulse_counter) uses GPIO6 for pulses and GPIO5 for UART TX. Change both settings before using it here.
- **Wake and battery.** Leave the ePulse J1 fuel-alert solder bridge open so GPIO1 serves only the wake button. The MAX17048 remains readable over I²C. Configure SDA/SCL as GPIO2/3 while awake for the gauge, ADS1015 and J11. LP I²C is unnecessary.
- **Bench checks pending.** Scope GPIO5 and carrier J1.1 during cold start and reset to confirm the meter defaults off. Then enable counting and check for supply dropouts through repeated sleep, wake and BLE transmissions. Compare retained counts against a known pulse train up to the meter's maximum rate. Measure total battery current with the meter running.

### ESP32-C6 pins and why we chose them

**Thing Plus and FireBeetle share the following five GPIOs.** For ePulse use the [separate settings above](#thingpulse-epulse-feather-c6). All five belong to the [low-power (LP) GPIO domain](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/peripherals/gpio.html). They avoid the ESP32-C6 boot straps (GPIO4, 5, 8, 9 and 15), so a pressed button or a sensor signal cannot change a boot strap through these connections.

Read each path from the carrier to the chip. The Thing Plus uses a WROOM-1 module containing a QFN40 chip. The FireBeetle uses the ESP32-C6FH4 in a QFN32 package directly on the board. The last number in each path is the physical chip pin. For example, wake uses **GPIO1** in firmware, **module pad 9** on the Thing Plus and **chip pin 7** on both hosts.

| Signal | Firmware | Thing Plus · carrier → J1 → module pad → chip pin | FireBeetle · carrier → host header → chip pin |
| --- | --- | --- | --- |
| Wake button | GPIO1 | J7.11 → J1.23 → 9 → 7 | J7.4 → P2.13 → 7 |
| Flow pulse | GPIO2 | J7.10 → J1.22 → 27 → 8 | J10.9 → P1.9 → 8 |
| Switched 5 V enable | GPIO3 | J7.9 → J1.21 → 26 → 9 | J10.8 → P1.8 → 9 |
| I²C data (SDA) | GPIO6 | J6.1 → J1.1 → 6 → 12 | J10.12 → P1.12 → R17 (499 Ω on host) → 12 |
| I²C clock (SCL) | GPIO7 | J6.2 → J1.2 → 7 → 13 | J10.13 → P1.13 → 13 |

The paths assume [JP1–JP3 select the fitted host](#solder-jumper-setup). SDA and SCL connect directly to both header footprints. Use the GPIO numbers even if the board labels differ. For example, A1 is GPIO1 on the Thing Plus and GPIO2 on the FireBeetle.

- **GPIO1 wakes the host.** The LP input supports active-low EXT1 wake. Carrier R15 pulls the line up to 3.3 V and pressing the J9 button grounds it. GPIO1 also serves as XTAL_32K_N, so leave the external 32 kHz crystal function disabled.
- **GPIO2 counts flow pulses.** U3 supplies a conditioned 3.3 V signal. GPIO2 can feed the hardware pulse counter (PCNT) while awake and generate LP GPIO interrupts during deep sleep. Its LP capability is the reason to use it over a general input that only works while awake.
- **GPIO3 controls meter power.** The LP core can drive this output while the main CPU sleeps. A high level enables U2. Carrier R5 pulls enable low when the pin is high impedance or JP1 is open.
- **GPIO6 and GPIO7 carry I²C data and clock.** They are the fixed SDA and SCL pins for the LP I²C peripheral. They also match the Thing Plus Qwiic and fuel-gauge bus, so the ADS1015 and J11 display can share it. Reserve these pins for I²C and avoid external pad JTAG on MTCK and MTDO.

Pin references: [SparkFun board CAD](https://github.com/sparkfun/SparkFun_Thing_Plus_ESP32_C6/blob/main/Hardware/Thing_Plus_ESP32_C6.brd) · [WROOM-1 module schematic](https://documentation.espressif.com/esp32-c6-wroom-1_wroom-1u_datasheet_en.pdf) · [DFRobot V1.0 and V1.1 schematics](https://dfimg.dfrobot.com/wiki/20576/DFR1075_firebeetle-esp32-c6-microcontroller_schematics_v1.zip) · [ESP32-C6 chip pin tables](https://documentation.espressif.com/esp32-c6_datasheet_en.pdf)

#### Sleep and host-specific settings

Use active-low EXT1 wakeup on GPIO1, debounce the momentary switch, and wait for its release before returning to sleep. The 3.3 V rail must remain powered for the button to wake the host. [ESP-IDF external wakeup](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/system/sleep_modes.html#external-wakeup-ext1)

During active operation, PCNT can count flow pulses without continuous CPU polling. For deep-sleep operation, implement pulse counting using LP-core GPIO interrupts and retain the accumulated count in LP memory. Configure the LP core and meter enable output (GPIO5 on ePulse, GPIO3 otherwise) so the flow sensor remains powered during every intended counting interval. Validate the pulse count and total power consumption during deep sleep at the actual sensor pulse rate. [ESP-IDF PCNT](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/peripherals/pcnt.html) · [ESP-IDF LP-core pulse-counting example](https://github.com/espressif/esp-idf/tree/v6.0/examples/system/ulp/lp_core/gpio_intr_pulse_counter) · [SparkFun hardware overview](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/hardware_overview/#pinout-qwiic-connector)

**Thing Plus.** Leave JP3 pads 2–3 open. The FireBeetle wake contact J7.4 reaches the Thing Plus microSD data line (GPIO21). Bridging both sides of JP3 would connect the wake button to that line.

**FireBeetle.** Set SDA to GPIO6 and SCL to GPIO7 explicitly, for example with `Wire.begin(6, 7)`. The [Arduino board definition](https://github.com/espressif/arduino-esp32/blob/master/variants/dfrobot_firebeetle2_esp32c6/pins_arduino.h) defaults to GPIO19/20. Leave the [GDI display connector](https://wiki.dfrobot.com/dfr1075/) unused because its LCD select, touch select and interrupt share GPIO1, GPIO6 and GPIO7. Use J11 for the OLED.

The FireBeetle's **499 Ω series resistor** on SDA and the carrier's **4.7 kΩ pull-up** are both labeled R17 on their respective boards. Extra display pull-ups raise the voltage seen at J11.3 when the ESP drives SDA low. With the display connected, check that voltage against both devices' input limits. The [ADS1015](https://www.ti.com/lit/ds/symlink/ads1013.pdf) specifies a maximum low input of 0.3 × VDD (0.99 V at 3.3 V).

### Complete host header pin map

The tables below use the **carrier's KiCad reference and pad number** as the physical PCB pin. Host pin numbers refer to SparkFun's J1 and DFRobot's P1/P2 in their published CAD. GPIO numbers are the ESP32-C6 firmware pin numbers. The host U1 pad is the physical pad of the ESP32-C6-WROOM-1 module on the Thing Plus or the ESP32-C6FH4 chip on the FireBeetle. The power and ground contacts connect to board rails, so they have no single GPIO.

The shared row J7 aligns Thing Plus J1.13–28 with FireBeetle P2.16–1. The FireBeetle's two additional antenna-end contacts P2.17–18 have no mating carrier pads.

#### Shared row J7

| Carrier PCB pin | Carrier PCB net / function | Thing Plus J1 pin | Thing Plus label / GPIO | Thing Plus U1 pad | FireBeetle P2 pin | FireBeetle label / GPIO | FireBeetle U1 pad | ePulse P1 pin / signal |
| --- | --- | ---: | --- | ---: | ---: | --- | ---: | --- |
| J7.1 | NC | 13 | BOOT / GPIO9 | 15 | 16 | D2 / GPIO8 | 14 | 16 / GPIO23 |
| J7.2 | NC | 14 | TX / GPIO16 | 25 | 15 | D3 / GPIO14 | 18 | 15 / GPIO16 |
| J7.3 | NC | 15 | RX / GPIO17 | 24 | 14 | NC | — | 14 / GPIO17 |
| J7.4 | FB_WAKE_N → JP3.3 | 16 | POCI / GPIO21 | 19 | 13 | D6 / GPIO1 | 7 | 13 / GPIO20 |
| J7.5 | NC | 17 | PICO / GPIO20 | 18 | 12 | D7 / GPIO18 | 23 | 12 / GPIO18 |
| J7.6 | NC | 18 | SCK / GPIO19 | 17 | 11 | BOOT / GPIO9 | 15 | 11 / GPIO19 |
| J7.7 | NC | 19 | A5 / GPIO5 | 5 | 10 | SDA / GPIO19 | 24 | 10 / GPIO22 |
| J7.8 | NC | 20 | A4 / GPIO4 | 4 | 9 | SCL / GPIO20 | 25 | 9 / GPIO4 |
| J7.9 | TP_5V_EN → JP1.1 | 21 | A3 / GPIO3 | 26 | 8 | MISO / GPIO21 | 26 | 8 / GPIO5 |
| J7.10 | TP_FLOW_PULSE → JP2.1 | 22 | A2 / GPIO2 | 27 | 7 | MOSI / GPIO22 | 27 | 7 / GPIO0 |
| J7.11 | TP_WAKE_N → JP3.1 | 23 | A1 / GPIO1 | 9 | 6 | SCK / GPIO23 | 28 | 6 / GPIO1 |
| J7.12 | NC | 24 | A0 / GPIO0 | 8 | 5 | NC | — | 5 / GPIO6 |
| J7.13 | GND | 25 | GND | — | 4 | GND | — | 4 / GND |
| J7.14 | NC | 26 | RGB / AREF / NC | — | 3 | NC | — | 3 / NC |
| J7.15 | +3V3 | 27 | 3V3 | — | 2 | 3V3 | — | 2 / 3V3 |
| J7.16 | NC | 28 | RST / CHIP_PU | 3 | 1 | RST / CHIP_PU | 4 | 1 / RESET |
| — | No carrier pad | — | — | — | 17 | TX / GPIO16 | 21 | — |
| — | No carrier pad | — | — | — | 18 | RX / GPIO17 | 22 | — |

NC in the carrier column means the contact is electrically unused by the carrier. J7.4, J7.9, J7.10 and J7.11 are isolated from the carrier function whenever their corresponding solder jumper side is open. On the Thing Plus, the RGB/AREF contact connects to the onboard RGB LED data output only if the RGB solder jumper is closed.

#### Thing Plus and ePulse row J6

| Carrier PCB pin | Carrier PCB net / function | Thing Plus J1 pin | Thing Plus label / GPIO | Thing Plus U1 pad | ePulse U3 pin / signal |
| --- | --- | ---: | --- | ---: | --- |
| J6.1 | I2C_SDA | 1 | SDA / GPIO6 | 6 | 12 / GPIO2 |
| J6.2 | I2C_SCL | 2 | SCL / GPIO7 | 7 | 11 / GPIO3 |
| J6.3 | NC | 3 | GPIO15 | 23 | 10 / GPIO7 |
| J6.4 | NC | 4 | GPIO23 | 21 | 9 / GPIO12 |
| J6.5 | NC | 5 | GPIO8 | 10 | 8 / GPIO13 |
| J6.6 | NC | 6 | GPIO10 | 11 | 7 / GPIO14 |
| J6.7 | NC | 7 | GPIO11 | 12 | 6 / GPIO15 |
| J6.8 | NC | 8 | GPIO22 | 20 | 5 / GPIO8 |
| J6.9 | NC | 9 | GPIO18 | 16 | 4 / GPIO21 |
| J6.10 | V_USB → D2.2 | 10 | VUSB | — | 3 / VBUS |
| J6.11 | NC | 11 | EN (regulator enable) | — | 2 / EN |
| J6.12 | V_BATT → D1.2 | 12 | VBAT | — | 1 / VBAT |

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

| Carrier PCB pin | PCB signal | Carrier circuit / destination | Thing Plus function | FireBeetle function | ePulse function |
| --- | --- | --- | --- | --- | --- |
| J1.1 | SW_5V | U2.6 switched 5 V | GPIO3 enables supply via J7.9/JP1 | GPIO3 enables supply via J10.8/JP1 | GPIO5 enables supply via J7.9/JP1 |
| J1.2 | GND | Ground | GND | GND | GND |
| J1.3 | FLOW_PULSE_RAW | R12 divider and protection → U3.2 → U3.4 → JP2.2 | GPIO2 via J7.10 | GPIO2 via J10.9 | GPIO0 via J7.10 |
| J2.1 | AIN0_IN | R8 → ADS1015 U1.4 (AIN0) | I²C GPIO6/7 | I²C GPIO6/7 | I²C GPIO2/3 |
| J2.2 | GND | Ground | GND | GND | GND |
| J3.1 | AIN1_IN | R9 → ADS1015 U1.5 (AIN1) | I²C GPIO6/7 | I²C GPIO6/7 | I²C GPIO2/3 |
| J3.2 | GND | Ground | GND | GND | GND |
| J4.1 | AIN2_IN | R10 → ADS1015 U1.6 (AIN2) | I²C GPIO6/7 | I²C GPIO6/7 | I²C GPIO2/3 |
| J4.2 | GND | Ground | GND | GND | GND |
| J5.1 | AIN3_IN | J8.3 → J8.2 → R11 → ADS1015 U1.7 (AIN3), with J8 shunt 2–3 | I²C GPIO6/7 | I²C GPIO6/7 | I²C GPIO2/3 |
| J5.2 | GND | Ground | GND | GND | GND |
| J8.1 | +3V3 | ADC rail-sense source | 3V3 | 3V3 | 3V3 |
| J8.2 | AIN3_SEL | R11 → ADS1015 U1.7 | I²C GPIO6/7 | I²C GPIO6/7 | I²C GPIO2/3 |
| J8.3 | AIN3_IN | J5.1 analog source | I²C GPIO6/7 | I²C GPIO6/7 | I²C GPIO2/3 |
| J9.1 | WAKE_BTN_RAW | R16 → WAKE_BTN_N → JP3.2 | GPIO1 via J7.11 | GPIO1 via J7.4 | GPIO1 via J7.11 |
| J9.2 | GND | Ground | GND | GND | GND |
| J11.1 | GND | Qwiic black wire | GND | GND | GND |
| J11.2 | +3V3 | Qwiic red wire | 3V3 | 3V3 | 3V3 |
| J11.3 | I2C_SDA | Qwiic blue wire / ADS1015 U1.9 | GPIO6 via J6.1 | GPIO6 via J10.12 | GPIO2 via J6.1 |
| J11.4 | I2C_SCL | Qwiic yellow wire / ADS1015 U1.10 | GPIO7 via J6.2 | GPIO7 via J10.13 | GPIO3 via J6.2 |

Choose GPIOs from the [header map](#header-map) for the installed board. The ADS1015 at 0x48 measures temperature on channels 0–2. J8 selects rail sensing or a fourth probe for channel 3.

## Solder jumper setup

Use full socket strips on the host. JP1–JP3 are between the side-entry connector bank and the host header rows, marked `EN`, `PULSE`, and `WAKE`. The board is fabricated with all three jumpers open. With power disconnected, bridge **1–2 toward `TP` on all three for Thing Plus or ePulse**, or **2–3 toward `FB` on all three for FireBeetle**. Bridge one side of each jumper.

| Jumper | Pad 1 · TP | Pad 2 · Carrier | Pad 3 · FB |
| --- | --- | --- | --- |
| JP1 | J7.9 | Switched 5 V enable | J10.8 |
| JP2 | J7.10 | Flow pulse | J10.9 |
| JP3 | J7.11 | Wake button | J7.4 |

With the host unplugged, verify continuity from each center pad to its selected pad and isolation from the opposite pad. The converter enable stays low when JP1 is open. Host selection leaves the I²C pin assignments and automatic converter power-source selection intact.

The FireBeetle VIN header contact is left open. D5 isolates the dedicated FireBeetle converter input from the existing USB and battery branches. The shared 3.3 V rail powers the ADC, pulse buffer, and J11 Qwiic. [J11 JLCPCB part C160404](https://jlcpcb.com/partdetail/JST-SM04B_SRSS_TB_LF_SN/C160404)

R17 and R18 provide 4.7 kΩ pull-ups on the carrier I²C bus. The ePulse adds 10 kΩ per line on GPIO2/3, giving about 3.2 kΩ in parallel. The FireBeetle has no onboard pull-ups on these pins. The Thing Plus has 2.2 kΩ onboard pull-ups enabled by default, so fitting both sets gives about 1.5 kΩ per line before any Qwiic device is attached. Check sink current and rise time with the intended display connected. [FireBeetle schematic](https://dfimg.dfrobot.com/5d57611a3416442fa39bffca/wiki/bed69691f668193cd504fca7d44d4dd1.pdf) · [SparkFun pull-ups](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/print_view/#solder-jumpers)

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

- Verify the pin locations and jumper settings on each supported board, including antenna clearance and access to the USB and Qwiic plugs.
- Check the screws and standoffs against the enclosure, radio antenna, and nearby cables on each assembled stack.
- Generate and review the fabrication and assembly exports for the selected host configuration.
- Confirm 5 V stays off during reset on each host. Test the converter on USB alone and at low battery while starting the meter and transmitting over BLE. Verify I²C, flow pulse counting, and wake from deep sleep on each host.
