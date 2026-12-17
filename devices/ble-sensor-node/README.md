# BLE sensor node

The SparkFun Thing Plus ESP32-C6 runs the node firmware and publishes temperature and flow readings over BLE. The FeatherWing adds the interfaces for the YF-G1 flow meter and clip-on pipe temperature probes.

See the [device BOM](BOM.md) for the parts needed to build and install one node.

Open the [FeatherWing project](pcb/esp32-c6-featherwing/esp32-c6-featherwing.kicad_pro) in KiCad 10. The two-layer prototype layout includes the Thing Plus headers, switched 5 V supply, protected meter pulse input, filtered ADS1015 inputs, and a header for a local wake button. J8 selects between 3.3 V rail sensing and a fourth analog input. The board still needs a physical stack-fit and bring-up check. See the [board requirements](pcb/esp32-c6-featherwing/requirements.md) for layout and assembly details and the [system architecture](../../docs/architecture.md) for how the node fits into the system.

The [dual-host carrier](pcb/esp32-c6-dual-host-carrier/README.md) adds a three-row footprint for the Thing Plus or FireBeetle 2 ESP32-C6 and a carrier-mounted Qwiic connector.

![Top-view alignment for both hosts, showing their header rows, solder-jumper settings, and mounting holes.](pcb/esp32-c6-dual-host-carrier/host-alignment.svg)

## Host board reference drawings

These are the two ESP32-C6 development boards supported by the dual-host carrier. Select an image to view it at full resolution.

| SparkFun Thing Plus ESP32-C6 (DEV-22924) | DFRobot FireBeetle 2 ESP32-C6 (DFR1075) |
| --- | --- |
| [![Thing Plus ESP32-C6 top-view header pinout](sparkfun_thing_plus_esp32_c6_header_pinout_top.png)](sparkfun_thing_plus_esp32_c6_header_pinout_top.png) | [![FireBeetle 2 ESP32-C6 top-view header pinout](firebeetle_esp32_c6_header_pinout_top.png)](firebeetle_esp32_c6_header_pinout_top.png) |
| [![Thing Plus ESP32-C6 dimensions](sparkfun_thing_plus_esp32_c6_dimensions.png)](sparkfun_thing_plus_esp32_c6_dimensions.png) | [![FireBeetle 2 ESP32-C6 V1.1 dimensions](Firebeetle_dimensions.png)](Firebeetle_dimensions.png) |
| 58.42 × 22.86 mm — [SparkFun hardware overview](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/hardware_overview/) · [CAD files](https://github.com/sparkfun/SparkFun_Thing_Plus_ESP32_C6/tree/main/Hardware) | 60.00 × 25.40 mm — [DFRobot hardware documentation](https://wiki.dfrobot.com/dfr1075/) · [Mechanical drawing](https://dfimg.dfrobot.com/wiki/20576/DFR1075_firebeetle-esp32-c6-microcontroller_dimension_v1.pdf) |

The labeled top views use [SparkFun's component-side photograph](https://github.com/sparkfun/SparkFun_Thing_Plus_ESP32_C6/blob/main/docs/assets/img/Thing_Plus_C6-Module.jpg) and the DFRobot component-side illustration, with labels based on the manufacturers' pin assignments. See also the [original Thing Plus bottom-side pinout](sparkfun_thing_plus_esp32_c6_header_pinout.jpg) and [original FireBeetle V1.0 pinout](firebeetle_header_pinout.png). The SparkFun dimension drawing credits Dryw Wade and is marked [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). Verify the actual host revision before assembly.

### Other Feather-format references

The supplied [SparkFun ESP32-WROOM header pinout](sparkfun_thing_plus_header_pinout.png) depicts WRL-15663, and the [ESP32-WROOM USB-C dimension drawing](SparkFun_Thing_Plus_ESP32-WROOM_C_dimensions.png) is for a separate model. Use them for comparison only. The supported DEV-22924 ESP32-C6 has different GPIO assignments and a 58.42 mm board length.

![Adafruit Feather ESP32 V2, SparkFun Thing Plus ESP32-C6, and DFRobot FireBeetle 2 ESP32-C6 form-factor comparison](firebeetle_vs_thingplus_vs_adafruitfeather.png)
