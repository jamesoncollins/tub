# BLE sensor node BOM

Quantities are per assembled node. The current Wing has one flow input and four configurable analog inputs used for temperature in the Tub Monitor build. The number of nodes and how they cover the inlet and outlet are still open. [System architecture](../../docs/architecture.md)

| Item | Qty per node | Current part or design | Potential solutions / products | Status and notes |
| --- | ---: | --- | --- | --- |
| BLE host board | 1 | SparkFun Thing Plus ESP32-C6, DEV-22924 | DFRobot FireBeetle 2 ESP32-C6 or a fully custom ESP32-C6 board | Thing Plus is the working choice. The other options were discussed earlier. [Board decision](../../docs/design-decisions.md#ble-node-board-and-sensor-interface) |
| Sensor FeatherWing PCB assembly | 1 | Custom PCB with downward-facing host headers | — | Assembly BOM generated from the [KiCad project](pcb/esp32-c6-featherwing/esp32-c6-featherwing.kicad_pro). |
| Rechargeable battery | 1 | TBD | Single-cell LiPo pack | Confirm capacity, fit, charging temperature range and plug polarity. |
| Inline flow meter | 1 | TBD | YF-G1 | Leading candidate. Confirm supplier variant, fittings, and pulse output. [Flow sensor notes](../../docs/flow-sensors.md) |
| Clip-on temperature probe | 1–4 | TBD | Thermometrics JS8741B or [Littelfuse NPCPG103F3T1NDM02](https://www.digikey.com/en/products/detail/littelfuse-inc/NPCPG103F3T1NDM02/1783443) | Up to three in rail-sense mode, or four with J8 set to J5. Select against measured pipe outside diameter and use the matching resistance curve. |
| AIN3 shunt | 1 | 2.54 mm removable shorting cap, C100114 | — | Install on J8 pins 1–2 for 3.3 V rail sensing or 2–3 to enable J5. [JLCPCB shunt catalog](https://jlcpcb.com/parts/2nd/Connectors/Shunts_Jumpers_3129) |
| Outdoor enclosure | 1 | TBD | Gasketed, UV-stabilized polycarbonate enclosure, such as the Hammond 1554 series | Size and internal mounts are open. Use a factory clear lid if fitting the optional screen. |
| Panel USB-C assembly | 1 | TBD | Gasketed receptacle with a sealing cap and short internal USB-C pigtail, such as the Lucid Electronics panel-mount assembly | Verify charging and programming with the selected assembly. |
| Sensor cable entries and harnesses | 1 per installed sensor | Cable gland and hand-terminated internal JST XH plug | XHP-3 for flow, XHP-2 for each temperature probe, with contacts sized to the wire | Match the gland to the cable profile and size, and the crimp to the conductor and insulation. [Sensor harness requirements](pcb/esp32-c6-featherwing/requirements.md#outdoor-enclosure-and-external-connectors) |
| Local display and mount | 0–1 | TBD | Small internal I²C display behind a clear lid | Optional. Include a cable and mount if fitted. |
| Local wake button and lead | 0–1 | Normally open momentary panel switch | Weather-sealed momentary push button with a two-wire lead | Use a two-pin 2.54 mm plug at J9. Match the switch seal and panel cutout to the enclosure. |
