# Rev B sensor hub layout audit

Board `tub-sensor-hub.kicad_pcb` · SHA-256 `fadda4a18324092a2ea3d53c86d09057363727f5274a42bf27820fcf8bf92d50`

Dimensions in mm, measured from KiCad's absolute origin. Review prompts only. See [audit notes](README.md#layout-audit) for thresholds and limitations.

## Findings

Priority marks the first items to inspect. Info includes conservative thresholds and via spacing, which alone cannot establish return quality.

### Review (5)

- **FB_VIN** B.Cu over In2 power gap · ~0.25 mm near (117.03, 102.42), ~0.25 mm near (117.03, 95.13)
- **I2C_SDA** 3 vias on 125.70 mm of track
- **SW_5V** F.Cu over In1 ground void · ~0.35 mm near (92.60, 75.40), ~0.40 mm near (92.59, 91.61), ~0.40 mm near (92.60, 59.20)
- **VIN5** F.Cu over In1 ground void · ~0.35 mm near (92.68, 107.16)
- **WAKE_BTN_N** B.Cu over In2 power gap · ~0.25 mm near (119.25, 102.18), ~0.35 mm near (122.29, 94.90)

### Info (31)

- **+3V3** F.Cu links plane contacts (158.24, 107.06) to (158.55, 106.19) over 1.96 mm. Check local bypass needs
- **C1** U1.8 front route 3.17 mm at (163.18, 66.93)
- **C10** U3.5 front route 3.02 mm at (114.41, 55.16)
- **C2** U2.10 front route 3.03 mm at (134.71, 89.46)
- **C20** U5.5 front route 3.45 mm at (114.41, 72.16)
- **C30** U6.5 front route 3.02 mm at (114.41, 89.16)
- **DQ5** B.Cu 1 long horizontal run, longest 10.93 mm at (152.11, 120.71). Layer changes farther than 3 mm from a GND via — 1, worst 4.05 mm at (150.01, 122.81)
- **DQ6** Layer changes farther than 3 mm from a GND via — 1, worst 3.80 mm at (157.25, 123.07)
- **DQ7** Layer changes farther than 3 mm from a GND via — 2, worst 5.89 mm at (168.78, 120.12)
- **EXT_SCL** Layer changes farther than 3 mm from a GND via — 1, worst 14.96 mm at (125.38, 137.15)
- **EXT_SDA** Layer changes farther than 3 mm from a GND via — 1, worst 10.97 mm at (120.93, 136.45)
- **FB_FLOW_PULSE** Layer changes farther than 3 mm from a GND via — 1, worst 9.68 mm at (134.14, 77.73)
- **FB_LED_A** B.Cu 1 long horizontal run, longest 7.41 mm at (137.30, 63.11). Layer changes farther than 3 mm from a GND via — 1, worst 17.14 mm at (132.55, 65.16)
- **FB_LED_B** Layer changes farther than 3 mm from a GND via — 2, worst 16.32 mm at (137.32, 65.16)
- **FB_WAKE_N** Layer changes farther than 3 mm from a GND via — 1, worst 10.98 mm at (140.11, 76.85)
- **GND** F.Cu links plane contacts (134.53, 93.18) to (136.83, 93.16) over 2.31 mm. Check local bypass needs. F.Cu links plane contacts (137.67, 88.14) to (138.56, 89.41) over 2.25 mm. Check local bypass needs
- **I2C_SCL** F.Cu 1 long vertical run, longest 7.73 mm at (154.08, 105.81). Layer changes farther than 3 mm from a GND via — 2, worst 6.55 mm at (158.61, 91.47)
- **I2C_SDA** F.Cu 1 long vertical run, longest 17.72 mm at (153.68, 113.81). Layer changes farther than 3 mm from a GND via — 2, worst 12.56 mm at (128.05, 66.36)
- **LED_A** Layer changes farther than 3 mm from a GND via — 2, worst 17.71 mm at (132.55, 63.86)
- **LED_B** Layer changes farther than 3 mm from a GND via — 2, worst 16.05 mm at (137.58, 63.86)
- **OW1** 4 vias on 49.98 mm of track. F.Cu 2 long vertical runs, longest 7.91 mm at (168.38, 87.03). Layer changes farther than 3 mm from a GND via — 4, worst 7.38 mm at (168.38, 79.12)
- **OW2** F.Cu 2 long vertical runs, longest 7.64 mm at (167.38, 86.76). Layer changes farther than 3 mm from a GND via — 2, worst 8.34 mm at (167.38, 79.12)
- **OW3** F.Cu 1 long vertical run, longest 9.04 mm at (166.38, 87.01)
- **OW_VCC** 1 pad over 4 mm from a plane contact, farthest 6.41 mm at (123.48, 134.56) (outside local plane fill)
- **PULSE3** Layer changes farther than 3 mm from a GND via — 2, worst 11.40 mm at (125.18, 80.14)
- **SW_5V** 3 pads over 4 mm from a plane contact, farthest 11.03 mm at (101.53, 55.16) (outside local plane fill). F.Cu links plane contacts (135.51, 95.38) to (136.61, 96.81) over 2.41 mm. Check local bypass needs. F.Cu links plane contacts (135.51, 95.38) to (136.61, 99.41) over 5.01 mm. Check local bypass needs. F.Cu links plane contacts (136.61, 96.81) to (136.61, 99.41) over 4.40 mm. Check local bypass needs
- **SW_5V_EN** F.Cu 1 long vertical run, longest 6.52 mm at (132.38, 83.33)
- **TP_5V_EN** Layer changes farther than 3 mm from a GND via — 1, worst 8.79 mm at (142.95, 81.12)
- **TP_LED_B** Layer changes farther than 3 mm from a GND via — 2, worst 17.67 mm at (132.90, 62.56)
- **VREF2V048** Layer changes farther than 3 mm from a GND via — 1, worst 4.68 mm at (150.24, 49.77)
- **WAKE_BTN_N** Layer changes farther than 3 mm from a GND via — 2, worst 13.93 mm at (101.39, 130.66)

## Local capacitor paths

Distances are centre to centre. Via columns follow front copper. A dash indicates a rail without an assigned plane.

| Pin | Cap | Rail | Direct | Routed | Supply via | GND via |
|---|---|---|---:|---:|---:|---:|
| U1.8 | C1 | +3V3 | 2.95 | 3.17 | 0.90 | 0.90 |
| U2.10 | C2 | PWR_VIN_OR | 2.82 | 3.03 | — | 0.92 |
| U2.6 | C3 | SW_5V | 2.66 | 2.67 | 0.90 | 0.90 |
| U2.6 | C4 | SW_5V | 5.25 | 5.27 | 0.90 | 0.90 |
| U3.5 | C10 | +3V3 | 2.85 | 3.02 | 0.90 | 0.90 |
| U4.4 | C11 (DNP) | +3V3 | 2.31 | 2.46 | 0.80 | 0.80 |
| U5.5 | C20 | +3V3 | 2.85 | 3.45 | 0.90 | 0.95 |
| U6.5 | C30 | +3V3 | 2.85 | 3.02 | 0.90 | 1.27 |
| U7.8 | C48 | +3V3 | 2.47 | 2.67 | 0.90 | 0.90 |
| U8.8 | C49 | +3V3 | 2.67 | 2.87 | 0.90 | 0.90 |
| U9.1 | C50 | +3V3 | 1.81 | 1.95 | 0.90 | 0.90 |
| U9.2 | C51 | VREF2V048 | 1.81 | 1.95 | — | 0.80 |

## TPS63802 geometry

| Switch net | Track | Direct to L1 | Local cap | GND via spacing | Projected loop proxy (mm²) |
|---|---:|---:|---|---:|---:|
| SW_5V_L1 | 2.67 | 2.52 | C2 | 5.52 | 4.98 |
| SW_5V_L2 | 2.67 | 2.52 | C3 | 6.19 | 5.40 |

## Saved plane coverage

Centreline sample pitch ≤0.05 mm. Same-net drill reliefs excluded.

- In1 ground void · 4 runs ≥0.2 mm, longest sampled 0.40 mm
- In2 power gap · 4 runs ≥0.2 mm, longest sampled 0.35 mm

## Routed copper

Totals include branches and optional routing. Zone copper and via barrels are excluded.

| Net | Track length | Min width | Vias | Length / pad tree |
|---|---:|---:|---:|---:|
| +3V3 | 43.93 | 0.30 | 21 | — |
| AIN0 | 9.12 | 0.20 | 0 | 1.12 |
| AIN0_IN | 4.80 | 0.20 | 0 | 1.08 |
| AIN1 | 7.57 | 0.20 | 0 | 1.05 |
| AIN1_IN | 4.99 | 0.20 | 0 | 1.08 |
| AIN2 | 7.57 | 0.20 | 0 | 1.05 |
| AIN2_IN | 5.18 | 0.20 | 0 | 1.07 |
| AIN3 | 9.12 | 0.20 | 0 | 1.12 |
| AIN3_IN | 5.37 | 0.20 | 0 | 1.06 |
| DQ1 | 22.41 | 0.20 | 2 | 1.10 |
| DQ2 | 34.34 | 0.20 | 2 | 1.10 |
| DQ3 | 45.75 | 0.20 | 2 | 1.08 |
| DQ4 | 59.18 | 0.20 | 2 | 1.10 |
| DQ5 | 51.37 | 0.20 | 2 | 1.20 |
| DQ6 | 45.35 | 0.20 | 2 | 1.38 |
| DQ7 | 34.72 | 0.20 | 2 | 1.39 |
| DQ8 | 23.58 | 0.20 | 0 | 1.03 |
| EXT_SCL | 81.95 | 0.20 | 1 | 1.11 |
| EXT_SDA | 83.00 | 0.20 | 1 | 1.10 |
| F1_FILT | 13.86 | 0.20 | 0 | 1.03 |
| F1_RAW | 18.60 | 0.20 | 0 | 1.05 |
| F2_FILT | 13.86 | 0.20 | 0 | 1.03 |
| F2_RAW | 18.27 | 0.20 | 0 | 1.05 |
| F3_FILT | 13.86 | 0.20 | 0 | 1.03 |
| F3_RAW | 17.93 | 0.20 | 0 | 1.04 |
| FB_3V3 | 8.32 | 0.76 | 0 | 1.08 |
| FB_5V_EN | 13.47 | 0.20 | 0 | 1.13 |
| FB_FLOW_PULSE | 19.05 | 0.20 | 1 | 1.11 |
| FB_LED_A | 17.29 | 0.20 | 1 | 1.07 |
| FB_LED_B | 15.53 | 0.20 | 2 | 1.39 |
| FB_VIN | 26.55 | 0.40 | 1 | 1.14 |
| FB_WAKE_N | 15.81 | 0.20 | 1 | 1.21 |
| GND | 61.66 | 0.30 | 65 | — |
| I2C_SCL | 103.31 | 0.20 | 2 | 1.11 |
| I2C_SDA | 125.70 | 0.20 | 3 | 1.33 |
| LED_A | 9.28 | 0.20 | 2 | 1.07 |
| LED_AN1 | 1.99 | 0.20 | 0 | 1.00 |
| LED_AN2 | 1.99 | 0.20 | 0 | 1.00 |
| LED_AN3 | 1.99 | 0.20 | 0 | 1.00 |
| LED_AN4 | 1.99 | 0.20 | 0 | 1.00 |
| LED_B | 7.43 | 0.20 | 2 | 1.30 |
| NTC1 | 8.05 | 0.20 | 0 | 1.05 |
| NTC2 | 5.40 | 0.20 | 0 | 1.00 |
| NTC3 | 5.53 | 0.20 | 0 | 1.02 |
| NTC4 | 7.89 | 0.20 | 0 | 1.07 |
| NTC5 | 9.65 | 0.20 | 0 | 1.07 |
| NTC6 | 6.79 | 0.20 | 0 | 1.14 |
| NTC7 | 6.92 | 0.20 | 0 | 1.13 |
| NTC8 | 7.44 | 0.20 | 0 | 1.13 |
| OW1 | 49.98 | 0.20 | 4 | 1.09 |
| OW2 | 40.59 | 0.20 | 2 | 1.12 |
| OW3 | 31.51 | 0.20 | 0 | 1.13 |
| OW4 | 25.90 | 0.20 | 0 | 1.09 |
| OW5 | 12.31 | 0.20 | 0 | 1.12 |
| OW6 | 13.91 | 0.20 | 0 | 1.07 |
| OW7 | 28.23 | 0.20 | 2 | 1.34 |
| OW8 | 33.00 | 0.20 | 2 | 1.08 |
| OW_VCC | 8.36 | 0.40 | 1 | — |
| PULL1 | 3.61 | 0.20 | 0 | 1.08 |
| PULL2 | 3.61 | 0.20 | 0 | 1.08 |
| PULL3 | 3.61 | 0.20 | 0 | 1.08 |
| PULSE1 | 30.40 | 0.20 | 0 | 1.12 |
| PULSE2 | 16.72 | 0.20 | 0 | 1.42 |
| PULSE3 | 51.11 | 0.20 | 2 | 1.01 |
| PWR_VIN_OR | 21.09 | 0.30 | 0 | 1.17 |
| QWIIC_V | 5.18 | 0.20 | 0 | 1.07 |
| SW_5V | 45.10 | 0.32 | 4 | — |
| SW_5V_EN | 19.06 | 0.20 | 2 | 1.21 |
| SW_5V_FB | 7.45 | 0.20 | 0 | 1.20 |
| SW_5V_L1 | 2.67 | 0.30 | 0 | 1.06 |
| SW_5V_L2 | 2.67 | 0.30 | 0 | 1.06 |
| TP_5V_EN | 21.66 | 0.20 | 1 | 1.36 |
| TP_FLOW_PULSE | 17.19 | 0.20 | 0 | 1.42 |
| TP_LED_A | 11.41 | 0.20 | 0 | 1.07 |
| TP_LED_B | 13.82 | 0.20 | 2 | 1.20 |
| TP_WAKE_N | 15.00 | 0.20 | 0 | 1.52 |
| VIN5 | 13.91 | 0.76 | 0 | 1.03 |
| VIN_LINK | 6.77 | 0.76 | 0 | 1.04 |
| VREF2V048 | 132.55 | 0.50 | 2 | 1.15 |
| V_BATT | 4.92 | 0.76 | 0 | 1.08 |
| V_USB | 35.53 | 0.80 | 0 | 1.16 |
| WAKE_BTN_N | 74.88 | 0.20 | 2 | 1.13 |
| WAKE_BTN_RAW | 10.15 | 0.20 | 0 | 1.03 |
