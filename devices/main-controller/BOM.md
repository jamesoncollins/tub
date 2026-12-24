# Main controller and display BOM

Quantities are per assembled main controller. The [system architecture](../../docs/architecture.md) calls for a BLE receiver and a display. Hardware selection is open.

| Item | Qty per unit | Current part or design | Potential solutions / products | Status and notes |
| --- | ---: | --- | --- | --- |
| Controller with BLE | 1 | TBD | [Integrated module](#integrated-controller-and-display-options) or standalone BLE controller | Verify BLE reception of temperature and flow readings from the sensor nodes. |
| Display | 1 | TBD | Built-in screen or separate display | One integrated module covers both rows. |
| Power supply or input harness | 1 | TBD | — | Select once the controller, display, and installation power source are known. |
| Enclosure and mounting hardware | 1 set | TBD | — | Select for the installation location, display visibility, and access to power and controls. |
| Internal wiring and connectors | As needed | TBD | — | Depends on whether the controller, display, and power input are separate or integrated. |

## Integrated controller and display options

| Candidate | Display | Controller and wireless |
| --- | --- | --- |
| [ELECROW CrowPanel Advance](https://www.amazon.com/dp/B0GLGWJP8B) | [5-inch 800 × 480 IPS capacitive touchscreen](https://www.elecrow.com/crowpanel-advanced-5inch-esp32-p4-hmi-ai-display-800x480-ips-touch-screen-with-wifi-6.html) | ESP32-P4 with ESP32-C6-MINI-1 for wireless connectivity |
| [Amazon ASIN B0H9RFC6KY](https://www.amazon.com/dp/B0H9RFC6KY) | Size, resolution and touch support unverified | Confirm model and BLE support. |
