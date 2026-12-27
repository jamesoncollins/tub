# Shared sensor hub protocol

This directory defines J11 communication between the [Rev B sensor hub](../../devices/ble-sensor-node/firmware/tub-sensor-hub/README.md)
and the [CrowPanel main controller](../../devices/main-controller/README.md).
The hub implements v1.2 with shared edit ownership across J11 and BLE.
Main controller integration is pending. The former single-byte test read
has been replaced by the status block.

- [FireBeetle BLE specification](ble.md) and [BLE header](include/hub_ble.h) cover discovery, access, long reads and control.
- [Register map](register-map.md) covers the transactions, field units, faults,
  snapshots, settings and commands.
- [C and C++ header](include/hub_protocol.h) provides constants, access checks
  and byte helpers. Add this directory’s `include/` to both projects' include
  paths and use `#include "hub_protocol.h"`. No ESP-IDF dependency is needed.
  Use the same repository revision for both ends.

## Example controller log

For a future text logger, capture once and log each flow meter with its session,
snapshot time, age, validity, faults, **actual** measurement window and rate.
Keep a controller timestamp for wall-clock time. This example shows just flow 1.

```csv
session,meter,snapshot_ms,age_ms,valid,faults,window_ms,rate_ml_min
42,1,10200,200,1,0,1000,12000
42,1,10600,600,1,0,1000,12000
42,1,12100,100,1,0,2000,9000
```

The first two rows both describe the window ending at 10000 ms
(snapshot time minus age). Count it once. The next window ends at 12000 ms.
Estimate volume for each distinct, valid window with
`litres = rate_ml_min × window_ms / 60000000`. These rows give
0.20 + 0.30 = **0.50 L**. Use wide arithmetic before multiplying.

Group by session and meter. Skip invalid readings and flag gaps if windows
are missing. Avoid counting overlapping intervals twice. Never extend a stale
rate across a restart. If an interval is missing, the difference in session
volume between two good snapshots in the same session can cover the interval
instead of integrating it. Do not add both estimates. Historical totals can
be calculated later without saving every pulse to hub flash.

## Validation

Run from this directory with Python 3, GCC and G++ on PATH. Set CC and CXX
to override the compiler executables.

```sh
python tests/check.py
```

The tests compile the header as C11 and C++11, check byte vectors and compare
every selector's access and write length with the Markdown directory. They do
not exercise a bus or firmware state machine.

For later integration, check a truncated read followed by a different selector,
a snapshot during sensor failure, save failure and reboot, calibration between
pulses, and repeated controller polls while the touchscreen is active.
