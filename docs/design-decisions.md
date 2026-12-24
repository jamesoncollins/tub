# Design decisions

Record each hardware or interface choice here with its status, rationale, and any checks that could change it. Keep the system requirements in [System architecture](architecture.md) and component specifications and test results in the relevant component notes.

## BLE node board and sensor interface

**Status** · Working choice

Use the SparkFun Thing Plus ESP32-C6 (DEV-22924) as the base board for the BLE sensor node. It provides BLE, LiPo charging, a battery fuel gauge, USB-C, and Qwiic. Supported alternatives are the [ThingPulse ePulse Feather C6](https://thingpulse.com/product/epulse-feather-low-power-esp32-c6/) and DFRobot FireBeetle 2 ESP32-C6. [SparkFun board documentation](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/introduction/), [DFRobot board documentation](https://www.dfrobot.com/product-2771.html)

The current add-on concept is a custom FeatherWing-style PCB with switchable 5 V meter power, a protected pulse input, and an ADS1015 over I²C for clip-on thermistor inputs. Before routing, confirm the header mapping against the exact board revision and verify the meter's electrical interface. [SparkFun schematic](https://docs.sparkfun.com/SparkFun_Thing_Plus_ESP32_C6/assets/board_files/Thing_Plus_ESP32_C6.pdf), [Flow sensor candidates](flow-sensors.md)

## Dual-host sensor carrier

**Status** · Routed prototype pending physical verification

The dual-host carrier supports three boards using two header layouts. All share J7. The Thing Plus and ePulse use J6, the TP jumper positions and the USB/battery converter inputs. The FireBeetle uses J10, the FB positions and a diode-isolated 3.3 V input. Select the firmware pin map separately from the jumper settings.

The ePulse retains the MAX17048 gauge and supports LP-core flow counting on GPIO0 with GPIO5 driving the converter. GPIO5 straps SDIO timing at reset. Check reset and uninterrupted meter power through sleep transitions before deployment. I²C runs only while awake. See the [carrier instructions](../devices/ble-sensor-node/pcb/esp32-c6-dual-host-carrier/README.md#thingpulse-epulse-feather-c6).

## Switched 5 V converter

**Status** · Selected for the draft schematic

Use the TI TPS63802DLAR buck-boost converter, JLCPCB part `C2845237`, to generate 5 V from the diode-ORed Thing Plus or ePulse `V_USB` and `V_BATT` rails. It supports a 1.3–5.5 V operating input range, requires more than 1.8 V at startup, and disconnects the load in shutdown. Use a GPIO-controlled enable with a default-off bias. Verify the converter input range after the diodes, including USB hot-plug and low battery, and bench-check 5 V startup and shutdown with the selected meter. [TI datasheet](https://www.ti.com/lit/ds/symlink/tps63802.pdf), [JLCPCB listing](https://jlcpcb.com/partdetail/TPS63802DLAR/C2845237)

## Flow meter

**Status** · Leading candidate pending verification

Evaluate the YF-G1 for both inlet and outlet flow measurements. Confirm the exact supplier part, plumbing fit, operating conditions, and pulse behavior before selecting it for the build. [Flow sensor candidates](flow-sensors.md)
