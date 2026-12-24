# Dual host carrier review • Thing Plus ESP32-C6

**Revised layout passes the KiCad checks.** The Thing Plus is the default assembly. Confirm physical fit and the supplier preview before ordering a prototype. Qualify the meter load, ripple, wake and flow behavior on hardware before production.

## Converter return and switch traces

The [original copper at 310c22b](dual-host-ground-return.png) routed the input capacitor return through the barrel of J7.13. Rerouting wake, adding local ground vias, shifting D2 by 0.65 mm and running R7 directly to U2.3 keep the revised return paths local. The updated C2 path changes layers at (111.45, 137.50) and (111.65, 141.00) mm.

![Revised converter ground path](dual-host-ground-return-revised.png)

| Ground pad to U2.8 | Original | Revised |
|---|---:|---:|
| C2 input | 59.2 mm | 6.1 mm |
| C3 output | 7.1 mm | 5.2 mm |
| C4 output | 18.3 mm | 7.8 mm |
| R7 feedback | 66.9 mm | 7.3 mm |

These are approximate grid distances through the ground fills, pads, tracks and plated connections at 48 pixels/mm, with diagonal moves counted as one step. They compare connectivity and exclude vertical barrel length. They do not predict impedance or current density.

**Two Copper width advisories remain.** The two inductor traces previously used 0.22 mm throughout. Each now uses 0.29 mm for the first 0.85 mm, then 0.45 and 0.50 mm to L1. At 0.50 mm pitch beside a 0.30 mm pad, the 0.20 mm clearance limits a centered trace to 0.30 mm. A uniform 0.40 mm trace would violate that clearance. No rule was relaxed. Check peak load, input droop and output ripple during low-battery startup against [TI TPS63802 guidance](https://www.ti.com/lit/ds/symlink/tps63802.pdf).

## Assembly checks

Moved the ground vias out of C4.2, R7.2, C5.2 and C9.2 and improved drill margins at nearby pads. All 82 via drills cleared the exported front and back mask openings and front paste apertures. The minimum nominal distance from drill edge to an aperture bounding box was 0.105 mm. Confirm fabricator tolerances and inspect the supplier preview.

The BOM and placement exports with DNP parts excluded contain the same 46 references. **Fit J6 and J7 on the back and leave J10 empty.** R14 is omitted for a driven flow output. Split hand-installed parts out of automated placement. Use matching sockets on the host. For FireBeetle, swap J6 for J10 before generating assembly files.

The three jumpers ship open. With power disconnected, bridge **1–2 toward TP on all three**. Check continuity to pad 1 and isolation from pad 3 with the host removed. JP3.3 goes to Thing Plus GPIO21, shared with microSD. A double bridge can ground that bus line through the wake button. An open JP1 leaves the meter off, an open JP2 loses pulses and an open JP3 loses wake.

## Thing Plus pin audit

All 28 carrier pad centers match [SparkFun DEV-22924 Eagle CAD](https://github.com/sparkfun/SparkFun_Thing_Plus_ESP32_C6/blob/main/Hardware/Thing_Plus_ESP32_C6.brd). For every pad, carrier X = 100 + Eagle X and carrier Y = 158.42 − Eagle Y in mm. J6 and J7 start at the antenna end. The four mounting centers match as well. SparkFun U1 is the module. The last numeric column identifies the silicon package pad inside it, using [Espressif's module pin table and internal schematic](https://documentation.espressif.com/esp32-c6-wroom-1_wroom-1u_datasheet_en.pdf).

| Function | Carrier route | SparkFun J1 | WROOM pad | C6 QFN40 pad | Firmware |
|---|---|---:|---:|---:|---|
| Wake | J9.1 → R16 → JP3.2–1 → J7.11 | 23 | 9 | 7 | GPIO1 low wakes |
| Flow | J1.3 → R12 → U3.2 → U3.4 → JP2.2–1 → J7.10 | 22 | 27 | 8 | GPIO2 input |
| Meter enable | J7.9 → JP1.1–2 → U2.1 | 21 | 26 | 9 | GPIO3 high enables |
| SDA | J6.1 ↔ U1.9, J11.3, empty J10.12 | 1 | 6 | 12 | GPIO6 |
| SCL | J6.2 ↔ U1.10, J11.4, empty J10.13 | 2 | 7 | 13 | GPIO7 |
| Isolated FB wake branch | J7.4 → JP3.3 only | 16 | 19 | — | GPIO21, leave isolated |
| USB supply | J6.10 → D2 anode | 10 | — | — | V_USB |
| Battery | J6.12 → D1 anode | 12 | — | — | V_BATT |
| Logic supply | J7.15 → +3V3 | 27 | 2 | — | 3.3 V |
| Return | J7.13 → GND | 25 | Ground pads | — | Ground |

Unused carrier contacts match SparkFun J1 in ascending order. J6.3–9 map to GPIO15, 23, 8, 10, 11, 22 and 18. J6.11 is regulator enable. J7.1–3 map to GPIO9, 16 and 17. J7.5–8 map to GPIO20, 19, 5 and 4. J7.12, 14 and 16 are GPIO0, LED data branch and reset. Some schematic symbol names on unused pads are misleading, e.g. J6.9 says GPIO0 but is GPIO18. Use the physical map for future changes.

The five selected pins support [LP GPIO and avoid boot straps](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/peripherals/gpio.html). GPIO6/7 also have JTAG functions. Avoid assigning external pad JTAG to the active I²C bus.

## Circuit checks and first-board acceptance

1. **Before power.** Check for rail shorts, correct header orientation, jumper isolation, D1/D2/D5 polarity and actual harness order. J1 is switched 5 V, ground, pulse. J2–J5 are analog then ground. J9 shorts wake to ground. J11 is ground, 3.3 V, SDA, SCL. Check cable pin order at the display end. Verify the PCB against a 1:1 print or physical stack, especially the USB plug under the roughly 8 mm carrier overhang, battery lead, Qwiic access, shunt and side-entry plugs. Keep metal out of H5/H6 beneath the module antenna. The two-layer copper keepout covers the main antenna area.
2. **Power.** D1 and D2 feed U2.10 through their common cathodes. D5's source is unused with J10 empty. R5 pulls enable down with 100 kΩ. MODE and AGND go to ground. The 470 nH inductor and two 22 µF output capacitors match TI's nominal guidance. Verify effective capacitance under bias. R6/R7 give 0.5 × (1 + 806/91) = **4.93 V nominal**. Check the delivered meter's minimum voltage. Test USB alone, battery alone at low charge and both together. Scope EN, VIN, 3.3 V and J1.1 through reset, meter startup, BLE transmit and sleep. Require no unintended turn-on, brownout or sustained backfeed. Measure off-state leakage and ripple with a short ground probe.
3. **Flow.** D3 sits near J1. R12/R13 and C9 feed the [3.3 V Schmitt buffer](https://www.ti.com/lit/ds/symlink/sn74lvc1g17.pdf) through a filtered node with D4. A driven 5 V high gives about 3.44 V. An open collector needs a pull-up, about 2.96 V at U3.2 with R14 fitted to 4.93 V. Identify the output type before fitting R14. Scope U3.2 and U3.4, check disconnected and unpowered states, and compare pulse totals with a known source at both flow extremes. Test while sampling a probe and transmitting. Check for interference where raw pulses pass below the converter output area.
4. **Wake and sleep.** R15 pulls J9.1 high through 10 kΩ. R16 adds 1 kΩ in series. Check low-level wake, release and repeated sleep without immediate retrigger. Meter-off sleep cannot count flow. Continuous counting requires retained GPIO3, a powered meter and a working LP counter. Compare counts and battery current in both modes.
5. **Analog.** [ADS1015](https://www.ti.com/lit/ds/symlink/ads1013.pdf) ADDR is grounded for 0x48. J2–J5 use 10 kΩ pull-ups, 1 kΩ series resistors and 100 nF filters into U1.4–7. J8 selects rail sense on 1–2 or J5 on 2–3. Test both positions with power off during changes. At ±4.096 V range, expect about 1.65 V with 10 kΩ to ground and about 3.3 V for rail sense. Check open, short and channel settling. J5 loses simultaneous rail sensing. Compare readings with the converter off and on because the channel 3 selector net alone has about 49 mm of routing.
6. **I²C.** R17/R18 and default host pull-ups give 4.7 kΩ in parallel with 2.2 kΩ, about 1.50 kΩ per line. At 0.4 V low this draws about 1.94 mA before display pull-ups. Check low levels and rise times with the actual cable and OLED. Confirm the ADC, MAX17048 and display operate together, then check idle current and bus recovery after sleep.

## FireBeetle 2 ESP32-C6 • DFR1075

**Pin mapping passes for both schematic files.** I checked the saved carrier pads and exported netlist against the [DFRobot V1.0 and V1.1 schematic archive](https://dfimg.dfrobot.com/wiki/20576/DFR1075_firebeetle-esp32-c6-microcontroller_schematics_v1.zip) and the [Espressif ESP32-C6FH4 QFN32 pin tables](https://documentation.espressif.com/esp32-c6_datasheet_en.pdf). The table gives physical pin numbers on DFRobot U1. All five are LP GPIOs and none are boot straps.

| Function | Carrier | DFRobot | U1 pin | GPIO and capability |
|---|---|---|---:|---|
| Wake | J9.1 → R16 → JP3.2–3 → J7.4 | P2.13 | 7 | GPIO1, active-low EXT1 wake |
| Flow | U3.4 → JP2.2–3 → J10.9 | P1.9 | 8 | GPIO2, PCNT while awake, LP GPIO interrupt in sleep |
| Meter enable | J10.8 → JP1.3–2 → U2.1 | P1.8 | 9 | GPIO3, digital and LP output |
| SDA | J10.12 ↔ U1.9 and J11.3 | P1.12 via host R17 | 12 | GPIO6, LP I²C SDA |
| SCL | J10.13 ↔ U1.10 and J11.4 | P1.13 | 13 | GPIO7, LP I²C SCL |

**Assembly.** Fit J7 and the 14-position J10, omit J6 and bridge JP1–JP3 on 2–3 only. P1.1 is the USB end of J10. J7.1 mates with P2.16 and J7.16 mates with P2.1 (reset). P2.17 and P2.18 at the antenna end stay unmatched. Never shift J7 up two positions. The 30 mating centers agree within about 0.02 mm with the [V1.1 vector drawing](https://dfimg.dfrobot.com/wiki/20576/DFR1075_firebeetle-esp32-c6-microcontroller_dimension_v1.pdf) scaled from its 22 × 56.6 mm mounting pattern. This comparison checks nominal geometry only. Dry-fit the sockets, unused contacts, H7 hardware, antenna area and USB cable.

**Pin sharing.** Use explicit SDA 6 and SCL 7 because the [Arduino board definition](https://github.com/espressif/arduino-esp32/blob/master/variants/dfrobot_firebeetle2_esp32c6/pins_arduino.h) defaults to 19 and 20. Leave the [GDI connector](https://wiki.dfrobot.com/dfr1075/) unused. It shares GPIO1, 6 and 7 with LCD chip select, touch select and interrupt. Avoid external pad JTAG on 6/7 and an external 32 kHz crystal on GPIO1. Verify [low-level EXT1 wake](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/system/sleep_modes.html). Continuous sleep counting needs the [LP counter](https://github.com/espressif/esp-idf/tree/v6.0/examples/system/ulp/lp_core/gpio_intr_pulse_counter) and retained sensor power.

**Check SDA with the display attached.** Both schematic files show a 499 Ω series resistor on the host (DFRobot R17). Carrier R17 is a separate 4.7 kΩ pull-up. For an ideal ESP output driving low, the bus sees approximately 0.32 V with the carrier alone, 0.58 V with a second 4.7 kΩ pull-up, or 0.82 V with a second 2.2 kΩ pull-up. Actual lows can be higher. The [ADS1015](https://www.ti.com/lit/ds/symlink/ads1013.pdf) limit is 0.3 × VDD, or 0.99 V at 3.3 V. Scope J11.3 during ESP-driven zeros and verify margin against both devices. Check rise time before changing pull-ups. The display's actual pull-ups are unverified.

**Power.** J7.15 and J7.13 mate with P2.2 (3.3 V) and P2.4 (ground). J10.2 feeds the converter through D5 from P1.2 (3.3 V). P1.1 is unused. The two schematics show different regulators. Scope 3.3 V and J1.1 during meter startup with BLE transmitting on USB and low battery. Confirm no brownout and adequate voltage at the meter. These checks are specific to FireBeetle qualification.

## Verification record

KiCad 10.0.9 and Copper reported zero ERC and DRC errors or warnings, unrouted connections and schematic parity differences. The DRC rerun included all track errors, exclusions and zone refill. All 63 schematic nets matched the previous netlist, and the 28 host coordinates and five active GPIO paths matched SparkFun CAD. Project rules and electrical clearances are unchanged. Copper also flags extended-part assembly fees. Confirm actual pricing with the supplier.

Physical fit, final supplier files and bench tests remain open. FireBeetle-only findings are advisory.
