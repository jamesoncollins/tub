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
| Panel-mount USB jack | 1 | Enclosure power inlet | Model TBD | Match the splitter input, current rating and enclosure sealing requirements. |
| Internal USB splitter cable | 1 | Separate USB-C leads to the CrowPanel and FireBeetle | [Candidate splitter](https://www.amazon.com/dp/B0F7RMHWV7) | Leave J12 disconnected and the J13 shunt removed. Check voltage at both boards under peak load. |
| Enclosure and mounting hardware | 1 set | [Hammond 1554V2GY](https://www.digikey.com/en/products/detail/hammond-manufacturing/1554V2GY/804775), gray polycarbonate | $52.00 | Candidate. See [fit study](enclosure-fit.svg). |
| Probe cable seal | 1 | [icotek 43734](https://kinequip.com/products/icotek-kel-dpz-32-7-round-cable-entry-plate-gray/), M32, seven 3.2–6.5 mm entries, $12.55 | [LAPP 52220146](https://www.newark.com/lapp/52220146/cable-gland-m32-x-1-5-2mm-6mm/dp/47AK7800), M32, eight 2–6 mm entries, $44.99 | Choose one after measuring all six round cable jackets. Use LAPP for eight channels if diameters fit. |
| Flow meter cable seal | 1 | [icotek 43737](https://us.rs-online.com/product/icotek/43737/72428848/), M25, four 3.2–5.2 mm entries, $15.42 | Individual glands for other diameters | Candidate for three round jacketed cables with bare ends. |

## Enclosure fit study

The [Hammond drawing](https://www.hammfg.com/files/parts/pdf/1554V2GY.pdf) shows a 240 × 160 × 90.5 mm box with 83.5 mm inside height. Plan the 100 × 100 mm sensor hub on a removable base plate with clearance for wiring and rear headers. Keep the bottom fittings in the base, away from lid screws and ribs. Allow a service loop to open the lid. Verify the USB seal with the cable plugged in.

In [Elecrow’s bare STEP model](https://github.com/Elecrow-RD/CrowPanel-Advanced-7inch-ESP32-P4-HMI-AI-Display-1024x600-IPS-Touch-Screen/tree/master/3D%20file) (ESP32-P4-7_0-inch-20251229.stp), the 176.9 × 104 mm PCB extends beyond the 164.9 × 100 mm touch glass. The modeled glass window is offset. Verify dimensions and USB plug clearance on the delivered revision before cutting. Rear mount with an unbroken compliant gasket on the opaque border and support the board at its mounting holes with a frame and compression stops. Avoid loading the LCD, obstructing the touch area or pinching flex cables. The lid face is 4 mm thick. Consider an outside bevel for edge access.

Feed unterminated cables individually through the membranes and leave spare ports intact. Check thread lengths and obtain matching locknuts and sealing washers as needed. Test the modified enclosure with electronics removed before installation. Original enclosure ratings do not establish the sealing of the finished assembly.

## Integrated controller and display options

| Candidate | Display | Controller and wireless |
| --- | --- | --- |
| [ELECROW CrowPanel Advance](https://www.amazon.com/dp/B0GLGWJP8B) | [5-inch 800 × 480 IPS capacitive touchscreen](https://www.elecrow.com/crowpanel-advanced-5inch-esp32-p4-hmi-ai-display-800x480-ips-touch-screen-with-wifi-6.html) | ESP32-P4 with ESP32-C6-MINI-1 for wireless connectivity |
| [Amazon ASIN B0H9RFC6KY](https://www.amazon.com/dp/B0H9RFC6KY) | Size, resolution and touch support unverified | Confirm model and BLE support. |
