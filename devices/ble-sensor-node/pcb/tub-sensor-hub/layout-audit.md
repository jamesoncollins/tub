# Rev B sensor hub layout audit

Board `tub-sensor-hub.kicad_pcb` · SHA-256 `fc4d2166187f1afa88e7066d024c558ae8c39c83560626210ce57a45f4ab37e3`

Dimensions in mm, measured from KiCad's absolute origin. Review prompts only. See [audit notes](README.md#layout-audit) for thresholds and limitations.

## Findings

Priority marks the first items to inspect. Info includes conservative thresholds and via spacing, which alone cannot establish return quality.

### Review (12)

- **+3V3** 51.24 mm below 0.3 mm, min 0.20 mm, longest narrow segment starts (88.04, 182.91)
- **DQ3** B.Cu over In2 power gap · ~0.40 mm near (151.73, 133.93)
- **DQ4** B.Cu over In2 power gap · ~0.40 mm near (151.73, 150.03)
- **DQ6** B.Cu over In2 power gap · ~0.30 mm near (146.08, 184.93)
- **DQ8** B.Cu over In2 power gap · ~0.35 mm near (117.10, 185.00)
- **FB_3V3** 7.03 mm below 0.3 mm, min 0.25 mm, longest narrow segment starts (100.07, 135.58)
- **FB_VIN** B.Cu over In2 power gap · ~0.25 mm near (91.84, 142.98), ~0.25 mm near (91.84, 150.26)
- **I2C_SCL** 3 vias on 106.91 mm of track
- **I2C_SDA** 4 vias on 130.98 mm of track
- **OW_VCC** 8.64 mm below 0.3 mm, min 0.20 mm, longest narrow segment starts (103.60, 187.27)
- **V_USB** 24.42 mm below 0.3 mm, min 0.20 mm, longest narrow segment starts (89.83, 147.36). Total 50.40 mm vs pad tree 29.01 mm (1.74x)
- **WAKE_BTN_N** B.Cu over In2 power gap · ~0.25 mm near (94.07, 150.02), ~0.35 mm near (97.11, 142.74)

### Optional (1)

- **C11** U4.4 front route no local path at (126.50, 150.18)

### Info (25)

- **C1** U1.8 front route 3.17 mm at (138.00, 114.78)
- **C10** U3.5 front route 3.02 mm at (89.22, 103.00)
- **C2** U2.10 front route 3.03 mm at (109.53, 137.30)
- **C20** U5.5 front route 3.51 mm at (89.22, 120.00)
- **C30** U6.5 front route 3.02 mm at (89.22, 137.00)
- **DQ5** 6 vias on 39.69 mm of track. Layer changes farther than 3 mm from a GND via — 3, worst 4.65 mm at (142.57, 168.25)
- **DQ6** Layer changes farther than 3 mm from a GND via — 1, worst 3.80 mm at (132.07, 170.92)
- **DQ7** Total 35.76 mm vs pad tree 19.93 mm (1.79x)
- **DQ8** Layer changes farther than 3 mm from a GND via — 1, worst 5.62 mm at (135.82, 172.79)
- **EXT_SCL** Layer changes farther than 3 mm from a GND via — 1, worst 14.84 mm at (100.19, 184.99)
- **EXT_SDA** Layer changes farther than 3 mm from a GND via — 1, worst 10.97 mm at (95.75, 184.29)
- **FB_FLOW_PULSE** Layer changes farther than 3 mm from a GND via — 1, worst 9.68 mm at (108.96, 125.57)
- **FB_WAKE_N** Layer changes farther than 3 mm from a GND via — 1, worst 10.98 mm at (114.92, 124.70)
- **I2C_SCL** Layer changes farther than 3 mm from a GND via — 3, worst 13.74 mm at (104.04, 109.00)
- **I2C_SDA** Layer changes farther than 3 mm from a GND via — 3, worst 18.28 mm at (109.80, 111.43)
- **OW1** Total 86.72 mm vs pad tree 49.03 mm (1.77x)
- **OW2** Total 65.06 mm vs pad tree 33.35 mm (1.95x)
- **OW6** Layer changes farther than 3 mm from a GND via — 2, worst 3.83 mm at (141.55, 167.53)
- **OW7** Layer changes farther than 3 mm from a GND via — 2, worst 7.25 mm at (136.98, 174.71)
- **OW8** Layer changes farther than 3 mm from a GND via — 1, worst 7.80 mm at (124.26, 175.54)
- **SW_5V** 0.75 mm below 0.3 mm, min 0.20 mm, longest narrow segment starts (110.32, 142.00)
- **SW_5V_EN** 4 vias on 30.63 mm of track. Total 30.63 mm vs pad tree 17.24 mm (1.78x)
- **TP_5V_EN** Layer changes farther than 3 mm from a GND via — 1, worst 8.98 mm at (117.77, 128.96)
- **TP_SCL** Layer changes farther than 3 mm from a GND via — 1, worst 17.82 mm at (108.23, 109.58)
- **WAKE_BTN_N** Layer changes farther than 3 mm from a GND via — 2, worst 13.93 mm at (76.21, 178.50)

## Local capacitor paths

Distances are centre to centre. Via columns follow front copper. A dash indicates a rail without an assigned plane.

| Pin | Cap | Rail | Direct | Routed | Supply via | GND via |
|---|---|---|---:|---:|---:|---:|
| U1.8 | C1 | +3V3 | 2.95 | 3.17 | 0.90 | 0.90 |
| U2.10 | C2 | PWR_VIN_OR | 2.82 | 3.03 | — | 1.00 |
| U2.6 | C3 | SW_5V | 2.66 | 2.73 | 0.90 | 0.90 |
| U2.6 | C4 | SW_5V | 5.25 | 5.33 | 0.90 | 0.90 |
| U3.5 | C10 | +3V3 | 2.85 | 3.02 | 0.90 | 0.90 |
| U4.4 | C11 (DNP) | +3V3 | 7.33 | unresolved | 1.31 | 0.80 |
| U5.5 | C20 | +3V3 | 2.85 | 3.51 | 0.90 | 0.95 |
| U6.5 | C30 | +3V3 | 2.85 | 3.02 | 0.90 | 1.28 |
| U7.8 | C48 | +3V3 | 2.47 | 2.67 | 0.90 | 0.90 |
| U8.8 | C49 | +3V3 | 2.67 | 2.89 | 0.90 | 0.90 |
| U9.1 | C50 | +3V3 | 1.81 | 1.95 | 0.90 | 0.90 |
| U9.2 | C51 | VREF2V048 | 1.81 | 1.95 | — | 0.80 |

## TPS63802 geometry

| Switch net | Track | Direct to L1 | Local cap | GND via spacing | Projected loop proxy (mm²) |
|---|---:|---:|---|---:|---:|
| SW_5V_L1 | 2.67 | 2.52 | C2 | 3.70 | 5.76 |
| SW_5V_L2 | 2.67 | 2.52 | C3 | 4.56 | 9.64 |

## Saved plane coverage

Centreline sample pitch ≤0.05 mm. Same-net drill reliefs excluded.

- In1 ground void · 0 runs ≥0.2 mm, longest sampled 0.00 mm
- In2 power gap · 8 runs ≥0.2 mm, longest sampled 0.40 mm

## Routed copper

Totals include branches and optional routing. Zone copper and via barrels are excluded.

| Net | Track length | Min width | Vias | Length / pad tree |
|---|---:|---:|---:|---:|
| +3V3 | 60.64 | 0.20 | 12 | — |
| AIN0 | 9.12 | 0.20 | 0 | 1.12 |
| AIN0_IN | 4.80 | 0.20 | 0 | 1.08 |
| AIN1 | 7.57 | 0.20 | 0 | 1.05 |
| AIN1_IN | 4.99 | 0.20 | 0 | 1.08 |
| AIN2 | 7.57 | 0.20 | 0 | 1.05 |
| AIN2_IN | 5.18 | 0.20 | 0 | 1.07 |
| AIN3 | 9.12 | 0.20 | 0 | 1.12 |
| AIN3_IN | 5.37 | 0.20 | 0 | 1.06 |
| DQ1 | 20.90 | 0.20 | 0 | 1.06 |
| DQ2 | 42.83 | 0.20 | 0 | 1.20 |
| DQ3 | 65.52 | 0.20 | 1 | 1.24 |
| DQ4 | 83.95 | 0.20 | 1 | 1.21 |
| DQ5 | 39.69 | 0.20 | 6 | 1.19 |
| DQ6 | 44.05 | 0.20 | 1 | 1.35 |
| DQ7 | 35.76 | 0.20 | 0 | 1.79 |
| DQ8 | 47.24 | 0.20 | 1 | 1.22 |
| EP_SCL | 9.56 | 0.20 | 0 | 1.03 |
| EP_SDA | 33.14 | 0.20 | 0 | 1.24 |
| EXT_SCL | 81.95 | 0.20 | 1 | 1.11 |
| EXT_SDA | 83.00 | 0.20 | 1 | 1.10 |
| F1_FILT | 13.86 | 0.20 | 0 | 1.03 |
| F1_RAW | 19.62 | 0.20 | 0 | 1.04 |
| F2_FILT | 13.86 | 0.20 | 0 | 1.03 |
| F2_RAW | 19.29 | 0.20 | 0 | 1.04 |
| F3_FILT | 13.86 | 0.20 | 0 | 1.03 |
| F3_RAW | 18.95 | 0.20 | 0 | 1.05 |
| FB_3V3 | 7.03 | 0.25 | 0 | 1.23 |
| FB_5V_EN | 12.63 | 0.20 | 0 | 1.09 |
| FB_FLOW_PULSE | 18.21 | 0.20 | 1 | 1.09 |
| FB_VIN | 25.70 | 0.40 | 1 | 1.11 |
| FB_WAKE_N | 14.90 | 0.20 | 1 | 1.10 |
| I2C_SCL | 106.91 | 0.20 | 3 | 1.13 |
| I2C_SDA | 130.98 | 0.20 | 4 | 1.32 |
| NTC1 | 10.18 | 0.20 | 0 | 1.33 |
| NTC2 | 7.55 | 0.20 | 0 | 1.40 |
| NTC3 | 7.68 | 0.20 | 0 | 1.42 |
| NTC4 | 9.97 | 0.20 | 0 | 1.36 |
| NTC5 | 12.98 | 0.20 | 0 | 1.44 |
| NTC6 | 8.39 | 0.20 | 0 | 1.41 |
| NTC7 | 8.52 | 0.20 | 0 | 1.40 |
| NTC8 | 9.57 | 0.20 | 0 | 1.45 |
| OW1 | 86.72 | 0.20 | 0 | 1.77 |
| OW2 | 65.06 | 0.20 | 0 | 1.95 |
| OW3 | 20.44 | 0.20 | 0 | 1.05 |
| OW4 | 19.23 | 0.20 | 0 | 1.42 |
| OW5 | 22.05 | 0.20 | 0 | 1.07 |
| OW6 | 35.34 | 0.20 | 2 | 1.14 |
| OW7 | 37.88 | 0.20 | 2 | 1.29 |
| OW8 | 46.04 | 0.20 | 2 | 1.22 |
| OW_VCC | 8.64 | 0.20 | 0 | — |
| PULL1 | 3.61 | 0.20 | 0 | 1.08 |
| PULL2 | 3.61 | 0.20 | 0 | 1.08 |
| PULL3 | 3.61 | 0.20 | 0 | 1.08 |
| PULSE1 | 31.82 | 0.20 | 0 | 1.08 |
| PULSE2 | 16.72 | 0.20 | 0 | 1.42 |
| PULSE3 | 27.94 | 0.20 | 0 | 1.10 |
| PWR_VIN_OR | 20.17 | 0.30 | 0 | 1.16 |
| QWIIC_V | 5.18 | 0.20 | 0 | 1.07 |
| SW_5V | 46.79 | 0.20 | 2 | — |
| SW_5V_EN | 30.63 | 0.20 | 4 | 1.78 |
| SW_5V_FB | 7.45 | 0.20 | 0 | 1.20 |
| SW_5V_L1 | 2.67 | 0.30 | 0 | 1.06 |
| SW_5V_L2 | 2.67 | 0.30 | 0 | 1.06 |
| TP_5V_EN | 21.93 | 0.20 | 1 | 1.32 |
| TP_FLOW_PULSE | 16.22 | 0.20 | 0 | 1.27 |
| TP_SCL | 9.43 | 0.20 | 1 | 1.03 |
| TP_SDA | 6.09 | 0.20 | 0 | 1.11 |
| TP_WAKE_N | 13.63 | 0.20 | 0 | 1.27 |
| VIN5 | 13.91 | 0.40 | 0 | 1.03 |
| VIN_LINK | 8.05 | 0.40 | 0 | 0.96 |
| VREF2V048 | 164.01 | 0.20 | 2 | 1.42 |
| V_BATT | 4.05 | 0.80 | 0 | 1.07 |
| V_USB | 50.40 | 0.20 | 0 | 1.74 |
| WAKE_BTN_N | 75.86 | 0.20 | 2 | 1.11 |
| WAKE_BTN_RAW | 10.15 | 0.20 | 0 | 1.03 |
