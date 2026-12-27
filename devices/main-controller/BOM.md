# Main controller and display BOM

[DigiKey shopping list for one FireBeetle prototype](digikey-order.md) · [Import CSV](digikey-order.csv)

One ELECROW CrowPanel Advance 7-inch ESP32-P4 (SKU DHE04107D, without camera) was ordered for the prototype. It combines the controller and display in one module.

| Order item | Amount (USD) |
| --- | ---: |
| 1 × CrowPanel Advance 7-inch | $48.90 |
| DDP Economy Express shipping (estimated 6–11 business days) | $16.53 |
| **Order total** | **$65.43** |

Quantities below are per assembled main controller.

| Item | Qty per unit | Current part or design | Potential solutions / products | Status and notes |
| --- | ---: | --- | --- | --- |
| Controller and display | 1 | CrowPanel Advance DHE04107D, ESP32-P4, Wi-Fi 6, 1024 × 600 IPS touchscreen | [Earlier candidates](#integrated-controller-and-display-options) | Ordered. Verify communication with the [Rev B sensor hub](../ble-sensor-node/pcb/tub-sensor-hub/README.md#power-and-display). |
| External USB supply | 1 | Fixed 5 V USB power | Model TBD | Keep mains outside the enclosure. Verify the shared current budget with both boards running and batteries charging. |
| Panel-mount USB jack | 1 | Coolgear CG-U3CMCF36-PM, 914 mm | Adafruit 6069 capped round inlet | Match the splitter input, current rating and enclosure sealing requirements. |
| Hub to display | 1 set | SparkFun 15109 Grove adapter, 18012 MultiPort and 17257 cable | 150 mm adapter alone if it reaches | [Check the Grove socket and J11 wiring](digikey-order.md#fit-checks). |
| Display retention | 1 set | Rear frame and compression stops | Four padded cabinet glass clips on the frame | Measure offset after dry fitting. Source locally. |
| Screen seal | 1 | Chip Quik NCS10B-20G neutral-cure silicone | Local sealant compatible with the lid and glass | Check adhesion on scrap before assembly. |
| Internal USB splitter cable | 1 | Separate USB-C leads to the CrowPanel and FireBeetle | [Candidate splitter](https://www.amazon.com/dp/B0F7RMHWV7) | Leave J12 disconnected and the J13 shunt removed. Check voltage at both boards under peak load. |
| Enclosure and mounting hardware | 1 set | [Bud PN-1340-A](https://www.digikey.com/en/products/detail/bud-industries/PN-1340-A/13907390), UV-resistant polycarbonate, USD 33.40 | Hammond 1554V2GY, USD 52 | Install the supplied lid gasket. Seal the display separately. |
| Probe cable seal | 1 | Heyco [3720-M8437GAL-ND](https://www.digikey.com/en/products/detail/heyco-products-corporation/M8437GAL/15907127), six 6.5 mm holes | icotek 43734, M32 | Include Heyco 8467 locknut for the 1″ NPT gland. Confirm jacket fit and stock. |
| Flow meter cable seal | 1 | Heyco M3234GAF, three 5.2 mm holes | Individual glands if needed | Verify jacket diameters. |

## Enclosure fit study

The [Bud drawing](https://www.budind.com/wp-content/uploads/2021/02/hbpn1340a-1.pdf) shows a 240 × 160 × 90 mm enclosure. The 176.9 × 104 mm display board leaves about 31.5 mm and 28 mm per side relative to the outer edges when centered. Allow for walls, screw posts, gasket channel, plugs and frame. The [original fit sketch](enclosure-fit.svg) applies only to the Hammond. Its [assembly drawing](https://www.hammfg.com/files/parts/pdf/1554V2GY.pdf) also lists a supplied gasket. Plan the 100 × 100 mm sensor hub on a removable base plate with clearance for wiring and rear headers. Keep the bottom fittings in the base, away from lid screws and ribs. Allow a service loop to open the lid. Verify the USB seal with the cable plugged in.

In [Elecrow’s bare STEP model](https://github.com/Elecrow-RD/CrowPanel-Advanced-7inch-ESP32-P4-HMI-AI-Display-1024x600-IPS-Touch-Screen/tree/master/3D%20file) (ESP32-P4-7_0-inch-20251229.stp), the 176.9 × 104 mm PCB extends beyond the 164.9 × 100 mm touch glass. The modeled glass window is offset. Verify dimensions and USB plug clearance on the delivered revision before cutting. Rear mount with an unbroken compliant gasket on the opaque border and support the board at its mounting holes with a frame and compression stops. Avoid loading the LCD, obstructing the touch area or pinching flex cables. Check lid thickness at the window. Consider an outside bevel for edge access.

The [DigiKey order](digikey-order.md#fit-checks) uses separate six-hole and three-hole Heyco glands for the probes and flow meters. Fill every gland hole with a matching jacket. For membrane entries, feed unterminated cables individually through the membranes and leave spare ports intact. Check thread lengths and obtain matching locknuts and sealing washers as needed. Test the modified enclosure with electronics removed before installation. Original enclosure ratings do not establish the sealing of the finished assembly.

## Integrated controller and display options

| Candidate | Display | Controller and wireless |
| --- | --- | --- |
| [ELECROW CrowPanel Advance](https://www.amazon.com/dp/B0GLGWJP8B) | [5-inch 800 × 480 IPS capacitive touchscreen](https://www.elecrow.com/crowpanel-advanced-5inch-esp32-p4-hmi-ai-display-800x480-ips-touch-screen-with-wifi-6.html) | ESP32-P4 with ESP32-C6-MINI-1 for wireless connectivity |
| [Amazon ASIN B0H9RFC6KY](https://www.amazon.com/dp/B0H9RFC6KY) | Size, resolution and touch support unverified | Confirm model and BLE support. |
