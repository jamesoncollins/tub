# BLE sensor node BOM

## Sensor hub Rev B — ordered probes

Finglai lists this order as awaiting shipment. All six probes are 10 kΩ B3950 NTCs for the [Rev B sensor hub](pcb/tub-sensor-hub/README.md#temperature-inputs). Connect each probe to G and D, leaving P unused. Two of the eight inputs remain available if all six probes go on one hub.

| Finglai part | Cable | Qty ordered | Unit USD | Total USD |
| --- | ---: | ---: | ---: | ---: |
| FTARP03-NTC-D6L50R10B3950S1 | 1 m | 2 | $3.55 | $7.10 |
| FTARP03-NTC-D6L50R10B3950S3 | 3 m | 2 | $5.32 | $10.64 |
| FTARP03-NTC-D6L50R10B3950S10 | 10 m | 2 | $8.27 | $16.54 |
| Probe subtotal | | 6 | | $34.28 |
| YunExpress Standard shipping | | | | $32.78 |
| **Order total including tax** | | | | **$67.06** |

## Earlier four-input carrier

**SparkFun prototype** · [DigiKey parts and assembly notes](digikey-order.md) · [Order CSV](digikey-order.csv). The CSV covers three nodes, each with two pipe probes and three 3 ft sensor extensions. Use small heat-shrink from home.

Quantities are per assembled node. The current Wing has one flow input and four configurable analog inputs used for temperature in the Tub Monitor build. The number of nodes and how they cover the inlet and outlet are still open. [System architecture](../../docs/architecture.md)

| Item | Qty per node | Current part or design | Potential solutions / products | Status and notes |
| --- | ---: | --- | --- | --- |
| BLE host board | 1 | SparkFun Thing Plus ESP32-C6, DEV-22924 | [ThingPulse ePulse Feather C6](https://thingpulse.com/product/epulse-feather-low-power-esp32-c6/) or DFRobot FireBeetle 2 ESP32-C6 (DFR1075) | Select one host. Thing Plus and ePulse use J6/J7 with different firmware pin maps. FireBeetle uses J10/J7. [Board decision](../../docs/design-decisions.md#ble-node-board-and-sensor-interface) |
| Sensor carrier PCB assembly | 1 | Dual-host ESP32-C6 carrier with side-entry connectors and Qwiic | [Original FeatherWing](pcb/esp32-c6-featherwing/esp32-c6-featherwing.kicad_pro) | Assembly BOM generated from the [dual-host KiCad project](pcb/esp32-c6-dual-host-carrier/esp32-c6-dual-host-carrier.kicad_pro). |
| Rechargeable battery | 1 | [SparkFun PRT-26059, 1500 mAh](https://www.digikey.com/en/products/detail/sparkfun-electronics/26059/25578460) | Protected single-cell 3.7 V Li-ion, JST-PH | Check polarity and clearance. [Charge at 10–45 °C](https://cdn.sparkfun.com/assets/c/1/6/c/f/LP783450_1500mAh_with_connector_.pdf). |
| Inline flow meter | 1 | TBD | YF-G1 | Leading candidate. Confirm supplier variant, fittings, and pulse output. [Flow sensor notes](../../docs/flow-sensors.md) |
| Pipe temperature probe | 2 | [Littelfuse NPCPG103F3T1NDM02 (USP7766)](https://www.digikey.com/en/products/detail/littelfuse-inc/USP7766/1783443) | Thermometrics JS8741B | J2 and J3. Use curve J and [alternate mounting on 1″ pipe](digikey-order.md#three-extension-harnesses). |
| AIN3 shunt | 1 | 2.54 mm removable shorting cap, C100114 | — | Install on J8 pins 1–2 for 3.3 V rail sensing or 2–3 to enable J5. [JLCPCB shunt catalog](https://jlcpcb.com/parts/2nd/Connectors/Shunts_Jumpers_3129) |
| Enclosure | 1 | Bud PNB-30417-CKO for sheltered prototype | UV-stabilized Hammond 1554 series for outdoor use | [Fit and drilling checks](digikey-order.md#enclosure-and-service-port) pending. |
| Panel USB-C assembly | 1 | Adafruit 6069 capped extension for sheltered testing | Gasketed IP-rated assembly for outdoor use | Verify charging, programming and plug clearance. |
| Sensor entries and harnesses | 2 glands, 3 cables | LAPP S2509 glands and Alpha Wire 1173C SL013 cable. One gland for flow and one shared by both probes. | JST XHP-3 for flow, two XHP-2 for probes and four JST ASXHSXH22K152 jumpers cut in half (seven ends used, one spare) | [Wiring and adhesive-lined splice sleeves](digikey-order.md#three-extension-harnesses). |
| Local OLED display | 0–1 | [Electropeak MC096GW, SKU LCD-01-125](https://electropeak.com/0-96-inch-i2c-oled-display-module-ssd1306) | [HS96L03W2C03 four-pin OLED module](https://jlcpcb.com/partdetail/HS96L03W2C03/C5248080) | Selected optional white 0.96″ SSD1306 128×64 I²C module, listed at $1.29. Mount separately using the Qwiic-to-header cable. |
| Local OLED cable | 1 per display | [Adafruit 4397, Qwiic to female sockets, 150 mm](https://www.adafruit.com/product/4397) | — | Listed at $0.95. Connect to carrier J11. Match the OLED's labeled GND, VCC, SCL and SDA pins to the cable (black, red, yellow and blue respectively), and secure the sockets. |
| Local OLED mount | 1 per display | TBD | Enclosure-mounted bracket or standoffs | Retain access to the carrier's sensor connectors and protect the display behind the enclosure window. |
| Local wake button and lead | 0–1 | Normally open momentary panel switch | Weather-sealed momentary push button with a two-wire lead | Use a two-pin 2.54 mm plug at J9. Match the switch seal and panel cutout to the enclosure. |
