# System architecture

Tub Monitor will measure water temperature and flow and send the readings over Bluetooth Low Energy (BLE) to a main controller that drives a display.

```mermaid
flowchart LR
    Temp[Temperature sensor] --> Node[BLE sensor node]
    Flow[Flow sensor] --> Node
    Node -->|BLE readings| Main[Main controller]
    Main --> Display[Display]
```

## BLE sensor node

- Each node must support at least one temperature sensor and at least one flow sensor. The system concept includes flow measurement at the inlet and outlet. The number of nodes and how the sensors are assigned to them are open.
- The working hardware design uses a rechargeable battery, one ESP32-C6 host (SparkFun Thing Plus, ThingPulse ePulse Feather C6 or DFRobot FireBeetle 2), and a FeatherWing-style sensor carrier. The add-on board would provide a switchable 5 V supply for the flow meter, a protected pulse input, and inputs for clip-on pipe temperature probes. [Board decision](design-decisions.md#ble-node-board-and-sensor-interface)
- The [FeatherWing requirements](../devices/ble-sensor-node/pcb/esp32-c6-featherwing/requirements.md) specify the board interfaces and bring-up checks.
- The planned operating pattern is to wake periodically, power and read the flow meter, read the temperature sensor, publish the readings over BLE, and return to sleep. About five seconds between readings is the initial target. The meter settling time and pulse-counting window will be determined by testing. [Flow sensor candidates](flow-sensors.md)

## Main controller and display

The main controller receives sensor readings over BLE and drives the display. The controller and display hardware and the BLE message format are open design decisions.
