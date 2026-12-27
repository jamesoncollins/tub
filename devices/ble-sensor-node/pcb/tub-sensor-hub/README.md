# Tub Monitor sensor hub · Rev B

KiCad 10 engineering prototype, 100 × 100 mm, four copper layers, 1.6 mm thick. Open [the project](tub-sensor-hub.kicad_pro) or [view the schematic](schematic.pdf). The original dual-host carrier is separate. The fitted ESP32-C6 runs all sensors in both wired and wireless configurations. Fabrication files are included. Firmware and hardware verification are pending.

## Enclosure mounting

H8–H11 are 3.2 mm non-plated M3 clearance holes on a 92 × 92 mm square. Each center is 4 mm from both adjacent edges. H1–H7 remain dedicated to the host boards. Check standoff height against the rear host and USB plug.

Use the Gerbers and matching placement files in `jlcpcb/corner-mount/` together. Earlier files put three temperature terminals on the bottom edge and use a different pitch.

## Copper layers

| Layer | Function |
| --- | --- |
| F.Cu | Components, local power and signal routing, ground vias |
| In1.Cu | Ground plane |
| In2.Cu | 3.3 V plane with separate SW_5V and OW_VCC regions |
| B.Cu | Rear headers and signal routing |

Both outer layers are free of copper pours. Local ground vias connect to In1.Cu. Keep the host antenna area clear on all four layers. SW_5V runs from the C3 and C4 output vias to the three flow terminals. OW_VCC runs along the right and bottom edges to all eight probe terminals. Leave JP58 open for NTC probes. The two inner Gerbers are required for power distribution.

## Assembly options

All 12 ports use [Kefa KF2EDGR-2.54-3P](https://www.lcsc.com/product-detail/C577595.html) right-angle headers (C577595, 2.54 mm pitch). Order [the mating screw plugs](../../lcsc-order.md) separately. Face the openings outwards. Pin rows are 5.5 mm inside each edge. Allow about 3.5 mm of housing overhang per side plus space to unplug the cables and bend the wires.

Read top to bottom with the front lettering upright. Label each harness before connecting power. All plugs fit all ports and a misplaced 5 V supply could damage a sensor input.

| Port | Edge | Top | Middle | Bottom |
| --- | --- | --- | --- | --- |
| T1–T8 (J20–J27) | Right | D (pin 3) | GND | P (leave empty for NTC) |
| Flow 1–3 (J1, J15, J16) | Left | Switched +5 V (pin 1) | GND | Signal |
| Optional input (J12) | Left | +5 V (pin 1) | GND | NC (leave empty) |

T1 starts 13.5 mm below the top edge. T2–T8 follow at 10.5 mm intervals. Connect each thermistor across D and G.

[Finglai's probe specifications](https://www.finglai.com/products/instruments/temperature-sensors/FTARP03/FTARP03-NTC-D6L50R10B3950S10.html) omit the conductor gauge. Check each stripped conductor against [Kefa's 20–28 AWG rating](https://www.kefaelectronic.com/KF2EDGK-2-54-Pluggable-terminal-block-pd49949864.html) before assembly. The probe diameter and outer cable diameter do not establish wire gauge.

Fit J7 on the back and **only one** of J6 or J10. Use the matching mounting holes. J10 takes a 14-position 2.54 mm header. Hand solder the rear headers. Leave J14 unpopulated unless ADC expansion is needed. Leave J13 unpopulated for USB or battery power. Fit the other components on the front. Check the mated plugs against the enclosure and the actual host USB clearance before ordering. J13 and J14 are factory DNP and excluded from the BOM and placement files. For the optional J12 input, hand fit a 1×2 header and a removable 2.54 mm shunt at J13.

**FireBeetle is the factory default.** For USB or battery power, leave all six selectors as fabricated. JP30 (meter power enable), JP32 (Flow 1), JP34 (wake), JP36 (LED A) and JP37 (LED B) have exposed copper links between centre and lower FB pads (1–2). JP40 ships open and only selects the optional J12 power route. No selector needs paste.

**For Thing Plus**, disconnect power and remove the host. Cut the lower copper link on each of JP30, JP32, JP34, JP36 and JP37. Verify each cut is open with a meter before soldering the centre to the upper TP pad (2–3). Never connect all three pads. To restore FireBeetle, remove the upper bridges, verify isolation and solder across the cuts. These instructions apply to the layout marked LED A and LED B under JP36 and JP37. Older boards marked SDA and SCL use different connections.

| Host | Rear row with J7 | JP30, JP32, JP34, JP36, JP37 | JP40 USB or battery | JP40 optional J12 only |
| --- | --- | --- | --- | --- |
| SparkFun Thing Plus C6 | J6 | Cut 1–2, solder 2–3 | Open | 1–2 |
| FireBeetle 2 C6 | J10 | 1–2 factory bridge | Open | 2–3 |

Both headers connect directly to the private I²C bus. Fit only one host. J6, J7 and J10 are factory DNP. Hand solder J7 and the selected row. Leave JP50–JP58 open for thermistors.

| Function | Carrier pins | Thing Plus GPIO | FireBeetle GPIO |
| --- | --- | --- | --- |
| Private SDA / SCL | J6.1/2 or J10.12/13 | 6/7 | 6/7 |
| External SDA / SCL | J7.7/8 | 5/4 | 19/20 |
| Flow 1 | J7.10 or J10.9 | 2 | 2 |
| Flow 2 | J6.6 or J10.6 | 10 | 5 |
| Flow 3 | J7.12 and J10.7 | 0 | 4 |
| Meter supply enable | J7.9 or J10.8 | 3 | 3 |
| Wake to ground | J7.11 or J7.4 | 1 | 1 |
| LED A | J6.3 or J7.2 | 15 | 14 |
| LED B | J6.5 or J7.5 | 8 | 18 |

On [FireBeetle 2 ESP32-C6 V1.1](https://dfimg.dfrobot.com/5d57611a3416442fa39bffca/wiki/bed69691f668193cd504fca7d44d4dd1.pdf), host R17 (499 Ω) is in series with GPIO5 (U1 pin 11, Flow 2 via J10.6). GPIO6 (U1 pin 12, private SDA via J10.12) does not pass through it. Hub R17 is a separate 4.7 kΩ SDA pull-up.

On [Thing Plus](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/assets/board_files/Thing_Plus_ESP32_C6.pdf), leave the onboard LP jumper at its factory GND setting. Moving it to GPIO15 would couple LED A to microSD and RGB power. Verify JP34, JP36 and JP37 isolate J7.4 (MISO), J7.2 (TX) and J7.5 (MOSI) respectively. J6.9 (SD CS) is unused by the hub. On FireBeetle confirm P2.5 (J7.12) is NC. See the [two-host verification notes](../../../../docs/rev-b-two-host-gpio-proposal.md).

## Low-current indicators

All four LEDs use [Kento KT-0603R](https://jlcpcb.com/partdetail/C2286) with the cathode on pad 1 (left on the board). Check polarity in the assembler preview. The LED and both resistor values were listed as JLCPCB Basic.

| Mark | LED | Feed | Series resistor | Approx. on current |
| --- | --- | --- | --- | --- |
| 3V3 | D30 | Logic rail | R80 [22 kΩ](https://jlcpcb.com/partdetail/C31850) | 68 µA |
| SW5 | D31 | Switched meter rail | R81 [47 kΩ](https://jlcpcb.com/partdetail/C25819) | 67 µA |
| A | D32 | 3.3 V via R82, JP36 selects sink | R82 22 kΩ | 68 µA |
| B | D33 | 3.3 V via R83, JP37 selects sink | R83 22 kΩ | 68 µA |

Estimates assume 1.8 V forward voltage and 4.93 V meter power. Verify visibility on the prototype. D30 draws current whenever 3.3 V is present, including sleep. Omit R80 for minimum standby current. Drive A and B **low to light, high to extinguish**. R84 pulls Thing Plus GPIO15 up to 3.3 V through 100 kΩ. SparkFun R1 does the same for GPIO8. Each pull-up adds approximately 33 µA when its output is low. Leave GPIO8 high during bootloader entry. Avoid simultaneous GDI use on FireBeetle.

## Power and display

- Prefer host USB or the host battery connector for first tests. **Remove the J13 shunt before plugging in USB.** J12 is an optional regulated, current-limited 5 V input, pin 1 positive, pin 2 ground. Check host VIN or V_USB support and backfeed with a meter before fitting the shunt. There is no automatic USB interlock. Never apply 5 V to VBAT.
- J7.15 supplies logic at 3.3 V and J7.13 is ground. D1/D2/D5 feed the TPS63802 from the available host rails. The converter defaults off. Nominal output is 4.93 V. Confirm source current, startup, ripple and voltage at the farthest meter under simultaneous load, especially when drawing from FireBeetle 3.3 V.
- J11 is the external bus. Pins 1–4 are GND, isolated supply pad, SDA and SCL. Leave JP4 open with a separately powered CrowPanel. Use a short signal-mapped adapter to P4 SDA GPIO45, SCL GPIO46 and GND after verifying the display revision. Check for signal backfeed with either device off. R42/R43 are optional pull-ups. Only bridge JP4 when supplying a compatible 3.3 V peripheral.
- R17/R18 are private 4.7 kΩ pull-ups. Check combined resistance with host pull-ups. Begin at 100 kHz and confirm U1 at 0x48, U7 at 0x49 and U8 at 0x4A for the NTC build.

## Temperature inputs

**Default build — eight two-wire 10 kΩ NTC probes.** Use one probe per terminal, connected between pin 2 (G, ground) and pin 3 (D, sense). Polarity does not matter. Leave pin 1 (P) unused. All P pins share OW_VCC, disconnected from host 3.3 V by open jumper JP58. Never supply an external voltage to a probe input.

| Terminals | Converter | I²C address | Channel order | Bias | Filter |
| --- | --- | --- | --- | --- | --- |
| T1–T4 / J20–J23 | U7 ADS1015 | 0x49, ADDR to VDD | AIN0–AIN3 | R60–R63 | R70–R73, C40–C43 |
| T5–T8 / J24–J27 | U8 ADS1015 | 0x4A, ADDR to SDA | AIN0–AIN3 | R64–R67 | R74–R77, C44–C47 |
| J14 expansion | U1 ADS1015 | 0x48, ADDR to GND | AIN0–AIN3 | None | R8–R11, C5–C8 |

U9 is a [TI REF3320](https://www.ti.com/lit/ds/symlink/ref33.pdf) supplied from 3.3 V with 1 µF on each side. Its 2.048 V output excites the dividers only. Each [ADS1015](https://www.ti.com/lit/ds/symlink/ads1015.pdf) uses its own internal reference. Select single-ended mode with a ±2.048 V range (1 mV/count). With ADDR wired to SDA on U8, observe TI's minimum 100 ns SDA hold after SCL falls. U1 still provides four independent expansion inputs.

Each probe has a 10 kΩ ±0.1%, 25 ppm/°C pull-up, a 1 kΩ series resistor and a 100 nF capacitor at the ADC input. D20–D27 are [TPD1E10B06](https://www.ti.com/product/TPD1E10B06) suppressors from each D terminal to ground. Keep them populated for long probe cables. A short from D to G draws about 205 µA through the pull-up, or 1.64 mA with all eight shorted, within U9’s 5 mA capability. This limits current for passive probe shorts only. External overvoltage, surges, grounding faults and direct shorts of the onboard reference are outside this protection.

U1, U7 and U8 leave ALERT/RDY unconnected. For single-shot readings, start the conversion and poll the Config register OS bit until it reads 1, with a timeout, then read the result. Keep the comparator disabled. An interrupt would be useful for threshold alarms or precise conversion timing.

### Bring-up and calibration

1. Confirm JP58 is open and pin 1 is isolated from 3.3 V. Measure U9 output at C51 and scan the private I²C bus.
2. Substitute a 10 kΩ precision resistor across G and D. Expect about 1.024 V (1024 counts). Check every input, including with the flow supply running. Allow at least 6 ms for the input filter to settle after power-up or changing the load.
3. Test an open input (near full scale) and a short (near zero). Verify the other channels and host remain operational. Flag faults before converting to resistance.
4. For valid readings use Rprobe = 10 kΩ × Vsense / (Vexc − Vsense). Use measured excitation for calibration and the probe vendor’s resistance table or coefficients. For a nominal B3950, 10 kΩ at 25 °C probe, 40 °C corresponds to about 5.30 kΩ and 0.709 V. Compare all probes in the same bath and test with actual cable lengths. Account for lead resistance, leakage, ADC loading and self-heating.

### Alternate assembly — digital 1-Wire

| Assembly | Fit | Leave unpopulated |
| --- | --- | --- |
| NTC (default) | U7–U9, C40–C51, R60–R67, R70–R77 | U4, C11. Leave JP50–JP58 open. |
| 1-Wire | U4, C11. Bridge JP50–JP58. | U7–U9, C40–C51, R60–R67, R70–R77 |

Use only one assembly for the whole board. Keep D20–D27 and R17/R18 in both. For the digital build JP58 supplies 3.3 V to P, JP50–JP57 connect D to the eight [DS2482-800](https://www.analog.com/media/en/technical-documentation/data-sheets/DS2482-800.pdf) channels and U4 responds at 0x18. Use powered probes, standard speed and active pull-up. Budget 1 nF for each entire branch. The NTC short-current limit does not apply to the digital supply.

## Flow and expansion

Flow terminals use pin 1 for switched meter power, pin 2 for ground and pin 3 for signal.


- **Flow 1–3** on J1/J15/J16 support nominal 5 V push-pull outputs with JP5/6/7 open. Bridge the corresponding jumper for an open collector requiring the 4.7 kΩ pull-up. Each signal passes through a 10 kΩ / 22 kΩ divider, 1 nF filter and 3.3 V Schmitt buffer. Do not attach 12 V or 24 V signals. Compare pulse counts to a reference at maximum rate on a 100 ft cable before relying on that distance.
- **J14** pins 1–6 are AIN0, AIN1, AIN2, AIN3, 3.3 V and GND. Keep analog inputs within 0–3.3 V. Check all four 12-bit ADS1015 channels with meter power switching.

## Layout audit

[Latest layout report](layout-audit.md) · [Read-only script](../../../../tools/pcb_audit.py)

Refill zones in KiCad and save before auditing. From the repository root in PowerShell, run

```powershell
$hub = "devices/ble-sensor-node/pcb/tub-sensor-hub"
$python = "C:\Program Files\KiCad\10.0\bin\python.exe"
& $python tools/pcb_audit.py -o "$hub/layout-audit.md"
& $python -m unittest discover -s tools -p test_pcb_audit.py
```

The script uses KiCad 10's bundled pcbnew module. The board path defaults to this hub. Pass a saved board as the first argument to check another revision with the same stack and references. Update the pin pairings and net classes in the script when changing the circuit. The report fingerprint identifies the exact PCB file checked. Run KiCad DRC separately.

### Interpreting the report

- **Bypass paths.** The script follows front-layer track endpoints and pad centres between assigned pins, capacitors and vias. A nearby via on another branch may have no local route. Over 3 mm to a primary capacitor or 1.5 mm to a plane via prompts inspection. Over twice those values gets priority. C4 is the second parallel output capacitor. C2 and C51 have no supply plane. A missing path can mean a plane connection or an endpoint the simplified graph could not resolve. Check [TI's ADS1015 layout guidance](https://www.ti.com/lit/ds/symlink/ads1015.pdf) before moving ADC capacitors.
- **Reference planes.** Sample non-ground trace centrelines over filled In1 ground and bottom traces over In2 power at ≤0.05 mm intervals. Ignore the same net's via and through-hole pad radii plus 0.30 mm. Report uncovered runs of at least 0.20 mm. A gap can be a plane split or clearance around another hole. Narrower voids, adjacent slots and trace edges can escape detection. Ground via distances over 3 mm at signal layer changes are context only. The adjacent reference changes from ground to power, so consider local plane-to-plane bypassing as well as ground vias.
- **Routes.** Length includes all routed branches, even on unselected host options. Compare against a minimum spanning tree of pad centres for nets without planes. Flag ratios over 1.6 with more than 5 mm extra length, three or more non-plane vias, and power segments narrower than 0.30 mm. Trace totals include sense branches and parallel paths. Check actual current and voltage drop before widening traces. These thresholds are screening choices, not electrical limits.
- **Routing cleanup.** The width check includes ground. The audit flags parallel same-net copper overlapping by more than 0.25 mm on one layer. Prefer horizontal signals on F.Cu and vertical signals on B.Cu. The opposite direction gets an advisory at 6 mm per segment. Keep short ADC connections and direct ESD paths on one layer when a layer change would add a detour.
- **Plane access.** Inspect surface links of at least 1 mm between vias or plated holes within the same zone fill. The graph follows track centrelines through bends and stops at intervening contacts. Separate islands can share a zone, and bypass circuits may need the direct link. Confirm connectivity in KiCad before removing copper. For front SMD pads over 4 mm from a same-net via or plated hole, the report checks fill under the farthest pad. Distance is straight-line and does not establish via clearance or current capacity.
- **Converter.** Inspect switch nets longer than 4 mm or using vias, and bottom signals projected under switch pads. The loop proxy joins the supply pin, both capacitor pads, nearest ground vias and U2 pin 8 with straight lines. It estimates projected geometry only. It cannot measure inductance, current density, noise or coupling through the planes. Compare with the [TPS63802 layout example](https://www.ti.com/lit/ds/symlink/tps63802.pdf).

## Release checks

Review power routing, return paths, cable fault protection and antenna clearance with the actual enclosure. Validate the selected host, headers and meter loads on the bench. Recheck assembly part numbers, orientations, DNP options, stock and the two-board JLCPCB quote before release.

