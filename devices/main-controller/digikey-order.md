# DigiKey shopping list for one tub monitor

[Import these eight lines](digikey-order.csv) for one CrowPanel enclosure with one [Rev B NTC hub](../ble-sensor-node/pcb/tub-sensor-hub/README.md). The [display](BOM.md) and [six probes](../ble-sensor-node/BOM.md) are already ordered. The assembled PCB is a separate purchase. Prices are US estimates before shipping, tax and tariffs.

| Qty | DigiKey part | Use | Line total (USD) |
| ---: | --- | --- | ---: |
| 1 | [HM1817-ND](https://www.digikey.com/en/products/detail/hammond-manufacturing/1554V2GY/804775) | Hammond 1554V2GY gray polycarbonate enclosure, 240 × 160 × 90.5 mm | 52.00 |
| 1 | [NCS10B-20G-ND](https://www.digikey.com/en/products/detail/chip-quik-inc/NCS10B-20G/10059560) | Chip Quik black neutral-cure silicone, 20 g. Skip if using GE Advanced Silicone 2 locally. | 3.95 |
| 1 | [1738-DFR1075-ND](https://www.digikey.com/en/products/detail/dfrobot/DFR1075/24344261) | DFRobot FireBeetle 2 ESP32-C6 | 6.90 |
| 1 | [S7014-ND](https://www.digikey.com/en/products/detail/sullins-connector-solutions/PPTC161LFBN-RC/810154) | 16-position socket on FireBeetle for J7 | 0.93 |
| 1 | [S7012-ND](https://www.digikey.com/en/products/detail/sullins-connector-solutions/PPTC141LFBN-RC/810152) | 14-position socket on FireBeetle for J10 | 0.87 |
| 1 | [S1011EC-40-ND](https://www.digikey.com/en/products/detail/sullins-connector-solutions/PRPC040SAAN-RC/2775214) | 40-pin breakaway strip for hub. Cut 16 + 14 for rear J7/J10 and 2 + 6 for front J13/J14. | 1.23 |
| 3 | [3720-M3234GAF-ND](https://www.digikey.com/en/products/detail/heyco-products-corporation/M3234GAF/15906623) | [Heyco 3-hole glands, 5.2 mm, 3/4″ NPT](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/6822/3720_Multi-Hole-Cordgrips-2.pdf), $4 each. Two for six probes and one for three flow meters. | 12.00 |
| 1 | [1528-6069-ND](https://www.digikey.com/en/products/detail/adafruit-industries-llc/6069/25897275) | [Adafruit 6069](https://www.adafruit.com/product/6069) capped USB-C panel inlet with an internal male plug. | 4.50 |
| | | **Estimated subtotal** | **82.38** |

**Before PCB assembly**, check the Rev B assembly table. For the USB-powered FireBeetle, bridge pads 2–3 on JP30, JP32 and JP34. Leave JP36, JP37 and JP40 open. Keep JP50–JP58 open for thermistors. Leave J6 empty, J13 unshunted and JP4 open for separate USB power. Dry-fit both sockets and check USB access before soldering.

## Fit checks

Confirm the 5.2 mm openings suit the actual cable jackets before ordering. Fill all three holes per gland. The USB inlet needs a female USB-C splitter input. Verify current capacity and use only in a sheltered location because sealing with a cable plugged in is unconfirmed.

Verify the [cutout and fitting clearances](enclosure-fit.svg) on the actual parts before drilling. Allow the sealant to cure fully and leak-test the enclosure without powered electronics.
