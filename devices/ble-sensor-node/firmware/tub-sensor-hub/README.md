# Rev B sensor hub firmware

Use the [NTC carrier with JP36/JP37 marked LED A/B](../../pcb/tub-sensor-hub/README.md).
The older layout marked SDA/SCL is incompatible. Fit one host and check the five
selectors with power off. FireBeetle uses factory links 1–2. Thing Plus needs
1–2 isolated and 2–3 bridged on JP30, JP32, JP34, JP36 and JP37. Keep its
onboard LP jumper at GND. Leave JP50–58 open for NTC and J13 off for USB.

## Build

Open the repository root in VS Code with **CMake Tools** installed. Run
**CMake: Select Configure Preset**, then **CMake: Build** with the matching
build preset. Use CMake 3.21 or newer and Ninja.

- **fb-debug** and **fb-release** use this workspace's local Windows cache
  under `build/esp` with ESP-IDF 5.5.3, Python 3.11 and Espressif GCC 14.2.
  Release uses ESP-IDF's performance optimization setting.
- **fb-idf** uses an activated ESP-IDF 5.5.3 environment. On a fresh checkout,
  launch VS Code from that shell and choose this preset. The SDK and tools
  are installed separately.

The equivalent commands from the repository root are

```sh
cmake --preset fb-debug
cmake --build --preset fb-debug
```

Each preset writes a separate `sdkconfig`, `compile_commands.json` and
`hub_firebeetle_full.bin` under `build/<preset>/`. The full image includes the
bootloader, partition table and application for flashing at offset zero.
Building never flashes a device.

### Direct ESP-IDF builds

From this directory in an activated ESP-IDF 5.5.3 shell, run the following
commands. Each build directory holds its own sdkconfig. FireBeetle is the
default when HUB_BOARD is omitted from a new build directory.

```sh
idf.py -B build/ble-fb -DHUB_BOARD=firebeetle build
idf.py -B build/thing_plus -DHUB_BOARD=thing_plus build
```

Use a fresh build directory to pick up the FireBeetle NimBLE defaults.
Use short build and toolchain paths on Windows. The binary names are
`hub_firebeetle.bin` and `hub_thing_plus.bin`. Both target ESP32-C6 using a
common 4 MB flash layout. These are application binaries. Use the corresponding
build's bootloader and partition table for first programming.

## Verification results

ESP-IDF 5.5.3 and Espressif GCC 14.2.0 built and linked the FireBeetle BLE profile.
The host tests exercise the register engine without ESP-IDF. From the repository
root, run the following with GCC and Python on the path.

```sh
gcc -std=c11 -Wall -Wextra -Werror -Isoftware/tub-sensor-hub-protocol/include -Idevices/ble-sensor-node/firmware/tub-sensor-hub/main devices/ble-sensor-node/firmware/tub-sensor-hub/main/registers.c devices/ble-sensor-node/firmware/tub-sensor-hub/main/ble_data.c devices/ble-sensor-node/firmware/tub-sensor-hub/tests/registers_test.c -lm -o hub_test
./hub_test
python software/tub-sensor-hub-protocol/tests/check.py
```

Host tests and image checks do not establish hardware operation.

## FireBeetle BLE

Follow the [GATT specification](../../../../software/tub-sensor-hub-protocol/ble.md)
for public reads and authenticated control. BLE needs working NVS.
The MAC-derived pairing code is predictable. One BLE client can connect
while the CrowPanel uses J11. An unsaved settings edit expires after
60 seconds without another edit or renewal. A BLE owner disconnect also
cancels its edit.

On hardware, verify unpaired long reads and control denial, passkey pairing,
bonded reconnect after reboot, and simultaneous J11 polling during BLE
edits. Check that the second writer receives LOCKED, an abandoned edit
rolls back and each interface retains its own snapshot during captures.

## Expected wiring

GPIO numbers below follow the current [schematic](../../pcb/tub-sensor-hub/tub-sensor-hub.kicad_sch).
[Pin checks](main/pins.h) reject overlapping assignments, reserved pins,
invalid I/O directions and a moved LP bus.

| Peripheral | FireBeetle | Thing Plus | Behavior |
| --- | --- | --- | --- |
| Sensor SDA / SCL | 6 / 7 | 6 / 7 | LP I²C master, 100 kHz, external pull-ups |
| J11 SDA / SCL | 19 / 20 | 5 / 4 | I²C0 slave, 7-bit address 0x32 by default |
| Flow 1 / 2 / 3 | 2 / 5 / 4 | 2 / 10 / 0 | Three independent PCNT units, rising edges |
| Meter enable | 3 | 3 | Active high, off at boot, controlled by register 0x51 |
| Wake | 1 | 1 | Low-level light-sleep wake armed, stays awake |
| LED A / B | 14 / 18 | 15 / 8 | Active low, latches preloaded high before output enable |

No SD, UART, RGB, gauge or USB application driver is started. Both ESP-IDF
application consoles are disabled. ROM boot behavior is separate. The Thing
Plus reserves GPIO18–22 for SD and detect, 16/17 for UART0, 12/13 for USB,
23 for RGB, 11 for gauge alert and 9 for BOOT. The fuel gauge shares the
private bus. The hub addresses only the three ADCs.

## J11 register interface

Use the [shared register map](../../../../software/tub-sensor-hub-protocol/register-map.md)
and header. Choose an unused address with `CONFIG_HUB_PANEL_ADDRESS`.
Write a one-byte selector and issue a repeated START for a 32-byte read.
Selector 0x00 returns status. Its first byte masked with 0x87 is 0x87 after a successful pass
over all three ADCs. Serialize writes and check the completion sequence
before sending another change.

Both sampling intervals default to one second. Polling every one or two
seconds is fine. Reads return cached results, even when overdue. Compare
per-channel sequences to detect repeated samples. Status bytes 6–7 mark
channels without a good result in the last two intervals. A powered-off
meter or one without calibration will also lack fresh flow data.

Meter power and both LEDs start off. Set a measured pulses-per-litre factor
for each meter before using converted rates. PCNT counts rising edges with
limit compensation at ±30000. Only an explicit save writes calibration and
intervals to the NVS namespace `hub`. A storage initialization failure leaves
defaults active and makes save report failure. No automatic partition erase
is performed.

The C6 slave v2 callbacks serve the published bank from the 32-byte hardware
FIFO. The response path uses the ESP-IDF 5.5 C6 HAL directly to flush any
previous partial response before releasing clock stretch. Recheck this path
on SDK changes. Test repeated START, short reads followed by reselection,
clock stretching during flash saves and shared touchscreen operation on hardware.

## Conflicts and remaining checks

- **Thing Plus** — Flow 3 moved to GPIO0 and LEDs to GPIO15/8. The previous
  SD and UART collisions are gone with the correct selector isolation.
  Check J7.4, J7.2 and J7.5 isolation. GPIO15 must not switch peripheral
  power. Confirm GPIO8 stays high for BOOT entry and check reset with the
  LEDs asserted. GPIO4/5 select SDIO timing.
- **FireBeetle V1.1** — Host R17 is on Flow 2. Confirm P2.5 is NC before
  fitting because J7.12 shares Flow 3 with J10.7. Leave GDI unused.
- **Both** — Confirm the actual panel revision, pull-ups, address and bus
  recovery. Leave JP4 open with separate panel power. Verify U8 SDA hold
  of at least 100 ns after SCL falls. Check pulse counts with known inputs
  across a rollover and verify wake, power switching and ADC conversions
  separately on hardware. A successful link cannot prove runtime allocation,
  electrical timing or coexistence with uninitialized devices.
