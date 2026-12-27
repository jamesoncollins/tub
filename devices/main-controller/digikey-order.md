# DigiKey shopping list for one tub monitor

[Import the 13-line draft](digikey-order.csv) for one CrowPanel enclosure with one [Rev B NTC hub](../ble-sensor-node/pcb/tub-sensor-hub/README.md). The [display](BOM.md) and [six probes](../ble-sensor-node/BOM.md) are already ordered. The assembled PCB is a separate purchase. Prices are US estimates before shipping, tax and tariffs. Check the display connector and cable diameters below before buying.

| Qty | DigiKey part | Use | Line total (USD) |
| ---: | --- | --- | ---: |
| 1 | [377-PN-1340-A-ND](https://www.digikey.com/en/products/detail/bud-industries/PN-1340-A/13907390) | Bud PN-1340-A, UV-resistant polycarbonate, 240 × 160 × 90 mm, loose silicone lid gasket | 33.40 |
| 1 | [NCS10B-20G-ND](https://www.digikey.com/en/products/detail/chip-quik-inc/NCS10B-20G/10059560) | Chip Quik black neutral-cure silicone, 20 g. Skip if using GE Advanced Silicone 2 locally. | 3.95 |
| 1 | [1738-DFR1075-ND](https://www.digikey.com/en/products/detail/dfrobot/DFR1075/24344261) | DFRobot FireBeetle 2 ESP32-C6 | 6.90 |
| 1 | [S7014-ND](https://www.digikey.com/en/products/detail/sullins-connector-solutions/PPTC161LFBN-RC/810154) | 16-position socket on FireBeetle for J7 | 0.93 |
| 1 | [S7012-ND](https://www.digikey.com/en/products/detail/sullins-connector-solutions/PPTC141LFBN-RC/810152) | 14-position socket on FireBeetle for J10 | 0.87 |
| 1 | [S1011EC-40-ND](https://www.digikey.com/en/products/detail/sullins-connector-solutions/PRPC040SAAN-RC/2775214) | 40-pin breakaway strip for hub. Cut 16 + 14 for rear J7/J10 and 2 + 6 for front J13/J14. | 1.23 |
| 1 | [3720-M8437GAL-ND](https://www.digikey.com/en/products/detail/heyco-products-corporation/M8437GAL/15907127) | Heyco 1″ NPT gland, six 6.5 mm holes for the probes. Zero stock at last check. | 5.82 |
| 1 | [3720-8467-ND](https://www.digikey.com/en/products/detail/heyco-products-corporation/8467/15906486) | Heyco 1″ NPT nylon locknut for the probe gland | 1.07 |
| 1 | [3720-M3234GAF-ND](https://www.digikey.com/en/products/detail/heyco-products-corporation/M3234GAF/15906623) | [Heyco 3-hole gland, 5.2 mm, 3/4″ NPT](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/6822/3720_Multi-Hole-Cordgrips-2.pdf), for the three flow meters only. | 4.00 |
| 1 | [6089-CG-U3CMCF36-PM-ND](https://www.digikey.com/en/products/detail/coolgear/CG-U3CMCF36-PM/13561493) | Coolgear panel USB-C receptacle to USB-C plug, 914 mm. Check stock and lead time. | 34.05 |
| 1 | [1568-15109-ND](https://www.digikey.com/en/products/detail/sparkfun-electronics/15109/9770721) | SparkFun Qwiic to I²C Grove, 150 mm | 1.95 |
| 1 | [1568-17257-ND](https://www.digikey.com/en/products/detail/sparkfun-electronics/17257/13629026) | SparkFun flexible Qwiic cable, 500 mm | 2.75 |
| 1 | [1568-18012-ND](https://www.digikey.com/en/products/detail/sparkfun-electronics/18012/13998109) | SparkFun Qwiic MultiPort to join the two cables | 2.50 |
| | | **Estimated subtotal** | **99.42** |

**Before PCB assembly**, check the [Rev B assembly table](../ble-sensor-node/pcb/tub-sensor-hub/README.md#assembly-options). On boards marked LED A and LED B under JP36 and JP37, leave the factory 1–2 copper links intact on JP30, JP32, JP34, JP36 and JP37 for the USB-powered FireBeetle. Leave JP40 open. Keep JP50–JP58 open for thermistors. Leave J6 empty, J13 unshunted and JP4 open for separate USB power. Dry-fit both sockets and check USB access before soldering.

## Fit checks

**Display cable.** Route J11 → 500 mm Qwiic → MultiPort → 150 mm Grove adapter → display for 650 mm of cable including the lid service loop. Verify the CrowPanel socket accepts Grove and check continuity on the actual harness. J11 pins 1, 3 and 4 must reach GND, SDA (GPIO45) and SCL (GPIO46) respectively. Keep JP4 open and isolate the supply wire to avoid energizing the spare MultiPort sockets from the display. Verify signal levels and test I²C with both boards running. If 150 mm reaches with the lid open, omit the extension and MultiPort to save $5.25.

**Enclosure.** Install the loose perimeter gasket shown in the [Bud drawing](https://www.budind.com/wp-content/uploads/2021/02/hbpn1340a-1.pdf). Seal the display separately. The [indoor ABS alternative](https://www.digikey.com/en/products/detail/bud-industries/PN-1340-DG/439777) costs $25.60 and [lacks UV stabilization](https://www.budind.com/product/nema-ip-rated-boxes/pn-series-nema-box/ip65-nema-4x-box-dark-gray-pn-1340-dg/).

**Six thermistors.** Check the M8437GAL lead time before ordering. Measure each cable jacket and confirm the gland grips and seals all six. The estimated 6 mm is based on the probe body. The [icotek 43734](https://www.icotek.com/en/products/cable-entry-plates/kel-dpz-round-43734) is a fallback with a different cutout (M32).

**Three flow meters.** Keep the 5.2 mm Heyco gland only if all three flow cable jackets fit. It includes a metal locknut. Measure the flow cables separately.

**USB.** The splitter needs a female USB-C input. For a shorter run, the capped round [Adafruit 6069](https://www.digikey.com/en/products/detail/adafruit-industries-llc/6069/25897275) costs $4.50 and brings the estimate to $69.87. The cutouts differ. Verify the chosen inlet's mounting pattern, current capacity and voltage at both boards under load. Use only in a sheltered location because sealing with a cable plugged in is unconfirmed.

**Glass retention (local purchase).** I couldn't verify a DigiKey glass clip for this stack. Dry-fit the gasket and rear support frame, then measure the offset from the inside lid surface to the frame. Try four padded cabinet glass retainer tabs of that offset, one near each corner, bearing on the frame. Use the PCB mounting holes and compression stops described in the [fit study](BOM.md#enclosure-fit-study). Keep point loads off the touch glass and clear the flex cables.

Dry-fit the display, hub, both locknuts and USB plug in the Bud box before drilling. The earlier [Hammond sketch](enclosure-fit.svg) uses different fittings and lid geometry. Allow the sealant to cure fully and leak-test the enclosure without powered electronics.
