# DigiKey order for three SparkFun sensor nodes

[Import the order CSV](digikey-order.csv) using the DigiKey part number and quantity columns. Each node uses two pipe probes and one flow meter, each with a 3 ft extension. The CSV includes three flow harnesses. Buy three [meters](../../docs/flow-sensors.md) and three [assembled carriers](pcb/esp32-c6-dual-host-carrier/README.md) separately.

**Estimated subtotal $306.19** for three nodes before the J8 shunts, shipping and tax. Prices are indicative US listing prices. Check current availability, packaging and pricing at checkout. Omit the last three items if your host and carrier already have mating headers and a shunt. Use 1/8″ tubing from home for the individual splices. One 48″ stick of 3/8″ tubing provides nine 4″ outer sleeves with 12″ left over.

| Qty | DigiKey part | Use | USD each |
| ---: | --- | --- | ---: |
| 3 | [1568-22924-ND](https://www.digikey.com/en/products/detail/sparkfun-electronics/22924/22321033) | SparkFun DEV-22924 Thing Plus ESP32-C6 | 22.50 |
| 6 | [5666-NPCPG103F3T1NDM02-ND](https://www.digikey.com/en/products/detail/littelfuse-inc/USP7766/1783443) | Littelfuse NPCPG103F3T1NDM02 (USP7766), 10 kΩ | 12.15 |
| 3 | [1568-26059-ND](https://www.digikey.com/en/products/detail/sparkfun-electronics/26059/25578460) | SparkFun PRT-26059, protected 1500 mAh | 16.54 |
| 3 | [377-PNB-30417-CKO-ND](https://www.digikey.com/en/products/detail/bud-industries/PNB-30417-CKO/26238928) | Bud PNB-30417-CKO, clear lid, sheltered prototype | 6.90 |
| 3 | [1528-6069-ND](https://www.digikey.com/en/products/detail/adafruit-industries-llc/6069/25897275) | Adafruit 6069 capped USB-C female to male extension | 4.50 |
| 6 | [2181-S2509-ND](https://www.digikey.com/en/products/detail/lapp/S2509/11200370) | LAPP SKINTOP S2509, M16 × 1.5 gland with locknut, two per case | 2.80 |
| 30 | [216-1173CSL013-DS-ND](https://www.digikey.com/en/products/detail/alpha-wire/1173C-SL013/12471132) | Alpha Wire 1173C SL013, 3 × 22 AWG, order by the foot | 1.15 |
| 9 | [455-2266-ND](https://www.digikey.com/en/products/detail/jst-sales-america-inc/XHP-2/555485) | JST XHP-2, six fitted and three spares | 0.10 |
| 6 | [455-2219-ND](https://www.digikey.com/en/products/detail/jst-sales-america-inc/XHP-3/1651017) | JST XHP-3, three fitted and three spares | 0.10 |
| 12 | [455-3240-ND](https://www.digikey.com/en/products/detail/jst-sales-america-inc/ASXHSXH22K152/6684931) | JST ASXHSXH22K152, 6″ black 22 AWG lead with an XH socket at each end | 0.81 |
| 1 | [3M161215-ND](https://www.digikey.com/en/products/detail/3m/EPS300-3-8-48-BLACK-125-PCS/3864674) | 3M EPS-300 adhesive-lined 3/8″ × 48″, one stick | 12.91 |
| 3 | [1528-1560-ND](https://www.digikey.com/en/products/detail/adafruit-industries-llc/2886/5823440) | Adafruit 2886, 12- and 16-position female headers | 0.95 |
| 3 | [S1011EC-40-ND](https://www.digikey.com/en/products/detail/sullins-connector-solutions/PRPC040SAAN-RC/2775214) | Sullins PRPC040SAAN-RC, 40-way 2.54 mm breakaway male strip | 1.23 |
| 3 | [23-0015381024-ND](https://www.digikey.com/en/products/detail/molex/0015381024/315121) | Molex 0015381024, 2.54 mm shunt | Check |

## Enclosure and service port

The [Bud PNB-30417-CKO drawing](https://www.budind.com/wp-content/uploads/PNB-30417-KO-CKO.pdf) gives 100.6 × 90.6 × 45 mm outside. The [PNB-30415-CKO](https://www.budind.com/wp-content/uploads/PNB-30415-KO-CKO.pdf) is only 52.6 mm wide. The bare carrier is 43.06 × 70.43 mm, leaving less than 9.6 mm across the narrow case for both walls, side-entry plugs and bends. Use the wider case for a trial fit.

**Sheltered prototype only.** [Bud specifies indoor UV exposure](https://www.budind.com/product/nema-ip-rated-boxes/pnb-series-ip67-plastic-box-with-knockouts/pnb-30417-cko-ip67-plastic-box-with-knockouts/). [Adafruit 6069](https://www.adafruit.com/product/6069) has a protective cap without a published ingress rating. For an exposed site use a UV-rated enclosure and a gasketed, rated USB assembly per the [outdoor requirements](pcb/esp32-c6-featherwing/requirements.md#outdoor-enclosure-and-external-connectors). Do not assume the modified assembly retains IP67.

1. Dry-fit the stack with the USB plug inserted and all three JST plugs connected. Allow for the case bosses, cable bends, gland locknuts, antenna clearance and lid. Keep the battery clear of screws, solder joints and the antenna. Choose mounting hardware after measuring the stack. Verify battery polarity. [SparkFun's cell datasheet](https://cdn.sparkfun.com/assets/c/1/6/c/f/LP783450_1500mAh_with_connector_.pdf) limits charging to 10–45 °C.
2. Remove all electronics. Leave the knockouts intact. Mark flat wall areas with room for seals and nuts on both sides. Step-drill two downward-facing holes per case for the M16 glands. Check the panel cutout against the actual gland before the final step. The USB fitting accepts 12–18 mm, so start at 12 mm and test the actual part. Deburr and clean before assembly. Verify sealing washers are fitted and give each cable a drip loop.
3. Fit the 12- and 16-pin sockets on the Thing Plus. If needed, cut the male strip into 12 and 16 pins for J6 and J7. Follow the [TP jumper setup](pcb/esp32-c6-dual-host-carrier/README.md#solder-jumper-setup). Leave J10 empty and fit J8 on 1–2. Test USB charging and firmware upload in both orientations.

## Three extension harnesses

Per node, allocate 10 ft of the 30 ft order of [Alpha 1173C](https://media.digikey.com/pdf/Data%20Sheets/Alpha%20Wire%20PDFs/1173C_Spec.pdf). Cut three 3 ft lengths after checking routing. Route the flow cable through one [S2509](https://www.lapp.com/en_CA/ca/skintop-slm/skintop-slrm/p/S2509) and both probe cables through the other. The 4–10 mm range is for a single round cable. The two 4.37 mm jackets span about 8.74 mm together but can leave gaps. Check each cable for slipping and rain-test the empty enclosure with cables installed before fitting electronics. Use a matching two-hole insert if a rated seal is needed.

For each node, cut four jumpers at their midpoints for eight 3″ pigtails with [JST XH](https://www.jst-mfg.com/product/pdf/eng/eXH.pdf) sockets already crimped. Use three for J1 and two each for J2 and J3. Save the eighth as a spare. No loose contacts or crimper are needed.

| Carrier | Pin 1 | Pin 2 | Pin 3 |
| --- | --- | --- | --- |
| J1 flow, XHP-3 | Red, switched 5 V | Black, ground | White, pulse |
| J2 and J3, XHP-2 | White, thermistor input | Black, ground | No third pin. Insulate unused red at both ends. |

- These colors apply to the extension cable. Verify the meter's own wiring and connector pin 1 before inserting the sockets. The thermistors have no polarity.
- Slide the outer sleeve onto the cable first. Stagger the soldered joints, insulate each with 1/8″ adhesive-lined tubing, then cover the bundle with 3/8″ tubing extending onto intact insulation at both ends. Test the sleeve fit before soldering. Flat zipcord and loose leads can leave water paths. Keep splices protected, strain-relieved and away from spray.
- Pass the cable through the gland and clamp the round jacket. Inside the case, label each black pigtail by signal and splice it to the corresponding extension wire. Use 1/8″ tubing on each of these seven additional joints. Insert the sockets into the keyed housings, tug-test each wire and check continuity and shorts with power disconnected.
- Each [USP7766](https://www.littelfuse.com/assetdocs/littelfuse-thermistor-probes-assemblies-usp7766-engineering-drawing?assetguid=8bbb82e4-3afa-4426-908a-2d1a02434636) has about 36″ of lead, giving roughly 6 ft total before trimming. Supplied clips fit 5/16″, 3/8″ and 1/2″ OD. For the 1″ pipe remove the undersized clip, hold the copper sensing surface against the cleaned pipe with suitable foil tape or a strap and cover with pipe insulation. Support the lead separately. Compare both probes side by side on the same pipe before installation. Tape, insulation and mounting hardware are local supplies outside the CSV.
