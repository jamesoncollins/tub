# Tub Monitor sensor hub · Rev A

KiCad 10 engineering prototype, 100 × 100 mm, two copper layers. Open [the project](tub-sensor-hub.kicad_pro) or [view the schematic](schematic.pdf). The original dual-host carrier is separate. The fitted ESP32-C6 runs all sensors in both wired and wireless configurations. No firmware or production files are included.

## Assembly options

Fit J7 on the back and **only one** of J6 or J10. Use the matching mounting holes. Hand solder the rear headers and J13/J14. Fit the other components on the front. Check the KF301 wire openings against the enclosure and the actual host USB clearance before ordering. J13 needs a removable 2.54 mm shunt supplied separately.

| Host | Rear row with J7 | Fit these zero-ohm links | Leave open |
| --- | --- | --- | --- |
| SparkFun Thing Plus C6 (default) | J6 | R30, R32, R34, R36, R37, R40 | R31, R33, R35, R38, R39, R41 |
| FireBeetle 2 C6 | J10 | R31, R33, R35, R41 | R30, R32, R34, R36–R40 |
| ePulse Feather C6 | J6 | R30, R32, R34, R38, R39 | R31, R33, R35, R36, R37, R40, R41 |

Confirm host revision and continuity before power-up. J10.12 and J10.13 connect directly to the private bus. J6, J7 and J10 are all factory DNP and excluded from the BOM and placement files. Source J7 and the selected rear row separately for hand assembly. Resistor DNP marks reflect the default host. Use the link table for alternate builds.

| Function | Carrier pins | Thing Plus GPIO | FireBeetle GPIO | ePulse GPIO |
| --- | --- | --- | --- | --- |
| Private SDA / SCL | J6.1/2, J10.12/13 or ePulse J7.12/J6.3 | 6/7 | 6/7 | 6/7 |
| External SDA / SCL | J7.7/8 | 5/4 | 19/20 | 22/4 |
| Flow 1 | J7.10 or J10.9 | 2 | 2 | 0 |
| Flow 2 | J6.6 or J10.6 | 10 | 5 | 14 |
| Flow 3 | J6.9 or J10.7 | 18 | 4 | 21 |
| Meter supply enable | J7.9 or J10.8 | 3 | 3 | 5 |
| Wake to ground | J7.11 or J7.4 | 1 | 1 | 1 |

Leave the Thing Plus microSD slot empty (GPIO18). Verify boot with both high and low flow inputs, GPIO4/5 strap states, host pull-ups, ePulse fuel alert and FireBeetle GPIO6 series resistance. Check GPIOs for startup contention. Validate simultaneous operation of both I²C controllers.

## Power and display

- Prefer host USB or the host battery connector for first tests. **Remove J13 before plugging in USB.** J12 is an optional regulated, current-limited 5 V input, pin 1 positive, pin 2 ground. Check host VIN or V_USB support and backfeed with a meter before fitting the shunt. There is no automatic USB interlock. Never apply 5 V to VBAT. Leave J13 off for ePulse.
- J7.15 supplies logic at 3.3 V and J7.13 is ground. D1/D2/D5 feed the TPS63802 from the available host rails. The converter defaults off. Nominal output is 4.93 V. Confirm source current, startup, ripple and voltage at the farthest meter under simultaneous load, especially when drawing from FireBeetle 3.3 V.
- J11 is the external bus. Pins 1–4 are GND, isolated supply pad, SDA and SCL. Leave JP4 open with a separately powered CrowPanel. Use a short signal-mapped adapter to P4 SDA GPIO45, SCL GPIO46 and GND after verifying the display revision. Check for signal backfeed with either device off. R42/R43 are optional pull-ups. Only bridge JP4 when supplying a compatible 3.3 V peripheral.
- R17/R18 are private 4.7 kΩ pull-ups. Check combined resistance with host pull-ups. Begin at 100 kHz and confirm U4 at 0x18 and U1 at 0x48.

## Sensor connections and qualification

All three-way terminals use pin 1 for supply, pin 2 for ground and pin 3 for signal.

- **T1–T8** on J20–J27 each serve a separate powered 3.3 V 1-Wire branch. Use standard speed and active pull-up. R50–R57 start at 0 Ω and D20–D27 provide data-line ESD suppression. Budget [1 nF per branch](https://www.analog.com/media/en/technical-documentation/data-sheets/DS2482-800.pdf) including the complete cable, board and probe. Test short cables first and record CRC failures as length increases. Field wiring has no galvanic isolation or sustained overvoltage protection.
- **Flow 1–3** on J1/J15/J16 support nominal 5 V push-pull outputs with JP5/6/7 open. Bridge the corresponding jumper for an open collector requiring the 4.7 kΩ pull-up. Each signal passes through a 10 kΩ / 22 kΩ divider, 1 nF filter and 3.3 V Schmitt buffer. Do not attach 12 V or 24 V signals. Compare pulse counts to a reference at maximum rate on a 100 ft cable before relying on that distance.
- **J14** pins 1–6 are AIN0, AIN1, AIN2, AIN3, 3.3 V and GND. Keep analog inputs within 0–3.3 V. Check all four 12-bit ADS1015 channels with meter power switching.

## Release checks

Review power routing, return paths, cable fault protection and antenna clearance with the actual enclosure. Validate the selected host, headers and meter loads on the bench. Recheck assembly part numbers, orientations, DNP options, stock and the two-board JLCPCB quote before release.

