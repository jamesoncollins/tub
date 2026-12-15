# ESP32-C6 sensor FeatherWing requirements

The Wing connects one YF-G1 flow meter and up to four clip-on pipe temperature probes to a SparkFun Thing Plus ESP32-C6 (DEV-22924). At least one temperature channel and one flow channel must operate together. The Thing Plus provides the BLE radio, USB-C, battery charging, and fuel gauge. [SparkFun hardware overview](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/hardware_overview/)

## Switched 5 V supply

- Provide the nominal 5 V `SW_5V` rail on battery alone and on USB with the battery removed. The TPS63802DLAR buck-boost takes its input from Schottky-ORed `V_USB` and `V_BATT`. J1 uses `SW_5V` for the YF-G1 in this build. Qualify total steady-state and startup load before using the rail for another device. [Converter decision](../../../../docs/design-decisions.md#switched-5-v-converter)
- Make the supply firmware-controlled and default it to off during reset and sleep. Isolate the meter from supply and pulse-line backfeed when the supply is off. Measure off-state current and meter settling time before settling on a sampling window.
- J1 is a three-pin JST XH header. Pins 1–3 carry switched 5 V, ground, and the raw pulse signal, respectively. Verify the delivered meter's lead assignments before making the harness. [Flow sensor notes](../../../../docs/flow-sensors.md)

## Protected pulse input

- Clamp cable transients with D3 near J1. R12 (10 kΩ), R13 (22 kΩ), C9 (1 nF), and D4 (5.1 V) attenuate, filter, bias and clamp the receiver input. U3, a 3.3 V SN74LVC1G17 Schmitt buffer, drives `FLOW_PULSE_3V3`. Keep D3's ground return short and C10 close to U3. [TI ESD diode datasheet](https://www.ti.com/lit/ds/symlink/tpd1e10b06.pdf), [TI Schmitt buffer datasheet](https://www.ti.com/lit/ds/symlink/sn74lvc1g17.pdf)
- Leave R14 (4.7 kΩ to `SW_5V`) unpopulated for a push-pull meter. Fit it for an open-drain or open-collector output after confirming the meter can sink the pull-up current. Verify pulse levels, startup, clean counting at both ends of the expected flow range, and behavior with the meter disconnected or unpowered.

## Pulse counting and sleep

- A2 / GPIO2 (J7.10) can feed the normal PCNT peripheral while the main system is active and is also an LP-domain GPIO. For counting with the main CPU in deep sleep, use an LP-core program that counts GPIO edges. The ESP-IDF example demonstrates this pattern. A wake-on-pin event by itself does not retain a pulse total. [ESP-IDF PCNT](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/peripherals/pcnt.html), [ESP-IDF LP-core pulse counter example](https://github.com/espressif/esp-idf/tree/v6.0/examples/system/ulp/lp_core/gpio_intr_pulse_counter)
- The periodic sampling mode switches `SW_5V` off between readings. Continuous counting during sleep is a separate firmware mode that must retain `SW_5V_EN` and keep U3 powered. Verify counts and current draw with the actual meter before enabling it.

## Configurable analog inputs

- J2–J5 use two-pin JST XH headers with the channel input on pin 1 and ground on pin 2. J2–J4 feed three ground-referenced inputs on the ADS1015 at I²C address `0x48`. J5 is available as the fourth input when selected by J8. For a passive clip-on NTC, fit the channel's 10 kΩ pull-up to 3.3 V. For a driven voltage, omit that pull-up and use a common ground. Keep the input within the ADC's supply rails and configure the gain for the expected span. [ADS1015 datasheet](https://www.ti.com/lit/ds/symlink/ads1013.pdf), [JLCPCB header C158012](https://jlcpcb.com/partdetail/JST-B2B_XH_A_LF_SN/C158012)
- **J8 mechanical selector.** With power off, install one 2.54 mm removable shunt on pins 1–2 for the default 3.3 V rail-sense mode, or 2–3 to read J5. Apply the matching firmware configuration. For rail-sense mode, sample the local rail and probe inputs close together at the same ±4.096 V range and calculate `R_NTC = R_pullup × probe_code / (rail_code − probe_code)`. Check both positions during bring-up and confirm the rail-sense reading against a meter on battery and USB. [JLCPCB J8 header C7501581](https://jlcpcb.com/partdetail/XUNPU-PH2_54_0103PZD/C7501581)
- Fit a 1 kΩ series resistor and a 100 nF shunt capacitor on the ADC side of each channel as the starting filter. Keep the capacitors close to the ADC, with short returns to its ground. The nominal cutoff is about 1.6 kHz with a low-impedance driver and about 265 Hz with a 10 kΩ probe and pull-up at 25 °C. Adjust the filter to the source impedance, required bandwidth and sample rate, and verify settling and noise on the board. [TI anti-aliasing guidance, §9.1.5](https://www.ti.com/lit/ds/symlink/ads1013.pdf#page=26)
- Share the host's I²C bus and verify its pull-ups and coexistence with the fuel gauge. Probe candidates are the Thermometrics JS8741B and Littelfuse NPCPG103F3T1NDM02 (USP7766), both 10 kΩ at 25 °C. Littelfuse supplies clips for 5/16, 3/8, and 1/2 inch pipe outside diameters and specifies R–T curve J. Check pipe fit before choosing a probe and use its own resistance curve for firmware calibration. Verify temperature conversion with known resistances and a mounted probe, including open and short faults. [Thermometrics JS8741](https://amphenol-sensors.com/en/thermometrics/assemblies/3359-js8741-pipe-clip), [Littelfuse USP7766 datasheet](https://www.littelfuse.com/assetdocs/littelfuse-thermistor-probes-assemblies-usp7766-datasheet?assetguid=59f094b0-d2a8-46e5-9ad5-bd4202b80b86)

## Outdoor enclosure and external connectors

The working layout is a gasketed, UV-stabilized polycarbonate enclosure with USB and sensor entries on the bottom wall where mounting permits. Leave the enclosure size and hole locations open until the actual connectors, cable bends, board stack and lid clearance can be checked together. [Outdoor enclosure example](https://www.hammfg.com/electronics/small-case/plastic/1554)

- **USB service port.** Use a gasketed panel-mount USB-C receptacle with a tethered sealing cap and a short internal USB-C pigtail to the Thing Plus. Secure the pigtail so insertion and cable loads stay at the panel. Verify charging, USB serial and firmware flashing with the selected assembly and intended cables in both plug orientations. Check the seal with the cap installed. If USB will stay connected outdoors, choose and verify a receptacle and mating plug rated for use together in that state. Check the selected battery's permitted charging temperature before using the port for unattended outdoor charging. [Capped USB-C pigtail example](https://www.lucidelectronics.com/product/usb-c/)
- **Sensor cables.** Feed the meter and thermistor leads through downward-facing glands before terminating them inside the enclosure. Use a three-pin XHP-3 housing for the meter and two-pin XHP-2 housings for the probes. Choose crimp contacts for the actual wire gauge and insulation diameter, or use pre-crimped pigtails with splices inside the enclosure. Put the gland seal on a cable profile it is rated for. The Littelfuse probe uses flat zipcord, so use a fitting rated for that profile or a suitable round-jacket lead at the penetration. Leave strain relief and a drip loop at each entry. [JST XH connector datasheet](https://www.jst-mfg.com/product/pdf/eng/eXH.pdf)
- **Optional local display.** Reserve space for a small display behind a factory clear lid, with access to the host's internal 3.3 V I²C/Qwiic connection. Leave the display and mount optional. Once selected, check readability outdoors, I²C addressing and pull-ups, and active and sleep current. [Host Qwiic connector](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/hardware_overview/#qwiic-connector)
- **Optional local wake button.** Connect a normally open momentary switch across J9 pin 1 (button signal) and pin 2 (ground). R15 pulls the input up to 3.3 V and R16 sits in series with A1 / GPIO1. Configure active-low EXT1 wake, debounce the button, and wait for release before returning to sleep. While awake, firmware can take a local reading and enable the optional display for a configurable timeout. The host's 3.3 V rail must remain powered for the button to wake it. [ESP32-C6 external wakeup](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/system/sleep_modes.html#external-wakeup-ext1)

## Host fit and bring-up

- Use two 2.54 mm pitch rows, 20.32 mm apart, with pin 1 at the antenna end of each row. The Wing uses downward-facing male headers that mate with sockets on the Thing Plus. Verify stack height and enclosure clearance on the assembled hardware, especially near the antenna, USB-C and host controls. [SparkFun Eagle hardware files](https://github.com/sparkfun/SparkFun_Thing_Plus_ESP32_C6/tree/main/Hardware), [Adafruit Feather specification](https://learn.adafruit.com/adafruit-feather/feather-specification)
- The Wing outline is 23.86 × 58.42 mm and extends 0.50 mm on each side of the Thing Plus for header pad clearance. Two 3.2 mm non-plated mounting holes align with the host's USB-end holes. Keep copper and components out of the area above the host antenna. The Wing includes an all-copper-layer rule area aligned to the antenna outline in SparkFun's layout. Verify the stacked fit, fastener clearance, and BLE range in the final enclosure. [SparkFun Eagle board](https://github.com/sparkfun/SparkFun_Thing_Plus_ESP32_C6/blob/main/Hardware/Thing_Plus_ESP32_C6.brd), [Espressif antenna placement guidance](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32c6/pcb-layout-design.html#general-principles-of-pcb-layout-for-modules-positioning-a-module-on-a-base-board)
- Use the verified mapping below. The pulse receiver drives the host through `FLOW_PULSE_3V3`.
- During bring-up, verify the switched supply and pulse count on battery and USB, check all four temperature inputs, and confirm that BLE transmission does not disturb the readings or reset the host.

| Wing header pin | SparkFun Eagle J1 pad | Host signal | Wing net |
| --- | ---: | --- | --- |
| J6.1 | 1 | SDA / IO6 | `I2C_SDA` |
| J6.2 | 2 | SCL / IO7 | `I2C_SCL` |
| J6.10 | 10 | V_USB | `V_USB` |
| J6.12 | 12 | V_BATT | `V_BATT` |
| J7.9 | 21 | A3 / IO3 | `SW_5V_EN` |
| J7.10 | 22 | A2 / LP GPIO2 | `FLOW_PULSE_3V3` |
| J7.11 | 23 | A1 / LP GPIO1 | `WAKE_BTN_N` |
| J7.13 | 25 | GND | `GND` |
| J7.15 | 27 | 3.3 V | `+3V3` |

## JLCPCB assembly sourcing

Select every populated FeatherWing component from the JLCPCB assembly library, including PCB-mounted connectors and headers. Record the manufacturer part number, JLCPCB C-number, and fitted or DNP state in the [KiCad schematic](esp32-c6-featherwing.kicad_sch). At release, export the assembly BOM from that schematic for the selected configuration and the placement file from the matching PCB. Check assembly-service compatibility and stock for the intended quantity. The [device BOM](../../BOM.md) counts one FeatherWing PCB assembly per node.

- Quote standard two-layer, 1.6 mm FR-4 with 1 oz outer copper, green solder mask, lead-free HASL, and tented through-vias. Use 0.20 mm minimum track width and copper clearance, 0.50 mm copper-to-edge clearance, and 0.60 mm via pads with 0.30 mm mechanical drills. [JLCPCB low-cost rules](https://jlcpcb.com/blog/custom-pcb-cost), [Board capabilities](https://jlcpcb.com/capabilities/pcb-capabilities)
- For a single-sided Economic PCBA quote, select the top-side parts and hand-solder the two downward-facing host headers J6 and J7. Compare the quote for the top-side through-hole parts as well. JLCPCB can add process tooling during order preparation. Review the assembly preview and confirm connector pin 1 and fitting orientation. [JLCPCB assembly capabilities](https://jlcpcb.com/capabilities/pcb-assembly-capabilities)

### Placement rotation corrections

JLCPCB Tools loads these exact LCSC part-number corrections from the tracked [project database](jlcpcb/project.db). Both positional offsets are zero. The project-local correction set contains only these three rules, so review other component orientations in the JLCPCB placement preview after regenerating the CSV. Check pin 1 and use the connector angles as imported when they match the table.

| References | LCSC part | Rotation correction | Expected CSV rotation |
| --- | --- | ---: | ---: |
| J2–J5 | `C158012` | +180° | 180° |
| J8 | `C7501581` | +90° | 90° |
| J9 | `C7501580` | +90° | 90° |
