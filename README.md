# Tub Monitor

This repository is the home for the Tub Monitor hardware set and the software that runs it. The project is in setup. Device designs and system-wide software will be listed here as they are added.

## Current design

The system will use a Bluetooth Low Energy (BLE) sensor node that can read at least one temperature sensor and at least one flow sensor. A separate main controller will receive the readings and drive the display.

- [System architecture](docs/architecture.md)
- [Design decisions](docs/design-decisions.md)
- [Flow sensor candidates](docs/flow-sensors.md)
- [FireBeetle firmware and CMake presets](devices/ble-sensor-node/firmware/tub-sensor-hub/README.md#build)
- [Shared sensor hub and CrowPanel I²C protocol](software/tub-sensor-hub-protocol/README.md)

| Device | Parts list |
| --- | --- |
| [BLE sensor node and FeatherWing](devices/ble-sensor-node/README.md) | [BLE sensor node BOM](devices/ble-sensor-node/BOM.md) |
| [Main controller and display](devices/main-controller/README.md) | [Main controller BOM](devices/main-controller/BOM.md) |

## Repository layout

| Path | Contents |
| --- | --- |
| `devices/<device-name>/` | One physical unit, with its build instructions and any firmware, PCB, or mechanical projects it uses. |
| `software/<project-name>/` | Software used across the system, with its own setup and operating instructions. |
| `docs/` | System architecture, assembly and wiring instructions, and verified hardware and software combinations. |

## Building the hardware set

Each device README will identify the project files and tool versions, link to the parts list, and describe the applicable fabrication, printing, assembly, firmware flashing, and checkout steps. Keep editable design files in their native project structure, alongside any print-ready files distributed with the device.

The system assembly guide will cover connections between devices, installation order, and first-power-on checks. Once a complete build is verified, the compatibility guide will record the PCB, firmware, mechanical, and shared software revisions used together. Publish versioned fabrication packages and firmware binaries with the matching GitHub release when they are ready to distribute.

## Existing calculator

Open the [tank heating calculator](tank-heating-calculator.html) in a browser.
