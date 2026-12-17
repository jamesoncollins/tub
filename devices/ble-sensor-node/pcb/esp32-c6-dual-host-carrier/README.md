# ESP32-C6 dual-host sensor carrier

Open the [project](esp32-c6-dual-host-carrier.kicad_pro) in KiCad 10. This routed revision uses the existing [FeatherWing sensor circuitry](../esp32-c6-featherwing/requirements.md) and accepts one ESP32-C6 host at a time, either the SparkFun Thing Plus DEV-22924 or DFRobot FireBeetle 2 DFR1075. Physical stack fit and bring-up are pending.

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

## Solder jumper setup

Use full socket strips on the host. JP1–JP3 are on the exposed edge of the carrier beside Qwiic, marked `EN`, `PULSE`, and `WAKE`. The board is fabricated with all three jumpers open. With power disconnected, bridge **1–2 toward `TP` on all three for Thing Plus**, or **2–3 toward `FB` on all three for FireBeetle**. Bridge one side of each jumper.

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

The three FireBeetle holes follow the 22.00 × 56.60 mm mounting pattern in the DFR1075 V1.1 drawing. H7 requires a narrow M2 head or spacer with outer diameter no greater than 3.5 mm to clear J11. The fourth FireBeetle drill would intersect H2. Install hardware for the selected host only. [DFRobot mechanical drawing](https://dfimg.dfrobot.com/wiki/20576/DFR1075_firebeetle-esp32-c6-microcontroller_dimension_v1.pdf)

The rectangular carrier is 29.06 × 62.35 mm with four 2.54 mm corner radii. J11 faces outward from the straight side edge. H5 and H6 are unplated drills in the antenna copper keepout, with specific DRC exclusions for those drills. The courtyard rules permit overlap between alternative mounting hardware and the narrow H7 head beside J11. Verify the physical stack and hardware before fabrication.

## Before fabrication

- Verify the pin locations and jumper settings on both physical stacks, including antenna clearance and access to the USB and Qwiic plugs.
- Check the screws and standoffs against the enclosure, radio antenna, and nearby cables on each assembled stack.
- Generate and review the fabrication and assembly exports for the selected host configuration.
- Confirm 5 V stays off during reset on both hosts. Test the converter on USB alone and at low battery while starting the meter and transmitting over BLE. Verify I²C, flow pulse counting, and wake from deep sleep on both hosts.
