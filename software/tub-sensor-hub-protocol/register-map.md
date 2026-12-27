# J11 register map v1.2

The CrowPanel is the I²C controller. The hub responds at a configurable
7-bit address (default `0x32`). The private ADC addresses never appear as
targets on J11. [hub_protocol.h](include/hub_protocol.h) defines the IDs,
offsets, flags and little-endian helpers for both builds.

## Transactions

- **Read** one block. Write one selector byte, issue a repeated START and
  read exactly 32 bytes. NACK the last byte and STOP. For example, select
  `0x11` to read the first live thermistor. Each read consumes its selector.
  Never send a bare read, including the old one-byte diagnostic read.
- **Write** one selector followed by exactly the specified payload, then STOP.
  For example, `80 01` captures a snapshot and `51 01` enables only meter power.
  A selector followed by STOP alone has no effect. Never concatenate writes.
- Serialize operations. Each read returns a coherent copy from one instant.
  No auto-increment between blocks. Discard incomplete responses and reselect.
  The hub discards leftover TX data after STOP. A missing or unreadable
  selector returns 32 bytes of FF. Treat that pattern as a protocol error.
- A bus ACK alone does not confirm application. Read status before a modifying
  write. Poll until the write sequence changes and the last register matches.
  Check the result before issuing the next write. While pending, report BUSY
  with the old sequence. On completion, publish the result and increment
  the sequence together, including on rejection. Reads never advance it.
  After a timeout or reboot reconcile state before retrying a reset or save.
- All offsets are decimal byte offsets. Integers are little-endian, signed
  fields use two’s complement. Zero unused bytes on transmission and ignore
  reserved bits on reception. Reject unknown major versions. Minor revisions
  may add fields in reserved space without changing existing meanings.

## Block directory

IDs are hexadecimal. Each channel occupies one whole block, ordered by
connector number. The final column excludes the selector.

| ID | Meaning | Access | Payload bytes written |
| --- | --- | --- | --- |
| 00 | Status and version | R | 0 |
| 10 | Live metadata | R | 0 |
| 11–18 | Live T1–T8 | R | 0 |
| 19–1B | Live flow 1–3 | R | 0 |
| 1C–1F | Live J14 AIN0–3 | R | 0 |
| 30 | Snapshot metadata | R | 0 |
| 31–38 | Snapshot T1–T8 | R | 0 |
| 39–3B | Snapshot flow 1–3 | R | 0 |
| 3C–3F | Snapshot J14 AIN0–3 | R | 0 |
| 50 | Intervals | RW | 8 |
| 51 | Temporary outputs | RW | 1 |
| 60–67 | T1–T8 calibration | RW | 12 |
| 68–6A | Flow 1–3 calibration | RW | 4 |
| 70–73 | J14 AIN0–3 calibration | RW | 8 |
| 80 | Command | W | 1 |

## Status

| Offset | Type | Meaning |
| --- | --- | --- |
| 0 | u8 | Bit 7 after first ADC poll. Bits 0, 1, 2 indicate responses from U1, U7, U8 at 0x48, 0x49, 0x4A. Mask with 0x87 to check ADC health. Bit 3 indicates J11 edit ownership and bit 4 indicates BLE ownership. |
| 1, 2 | u8 each | Major, minor |
| 3 | u8 | 1 if active persistent settings differ from the saved set, otherwise 0 |
| 4, 5 | u8 each | Last modifying selector and result |
| 6 | u16 | Live stale mask. Bits 0–7 are T1–T8, 8–10 are flow 1–3, 11–14 are J14 AIN0–3. Bit 15 is reserved. |
| 8 | u32 | Completed write sequence, starts at zero, wraps modulo 2³² |
| 12 | u32 | Current snapshot ID, zero before first capture |
| 16 | u64 | Current session ID, changes on boot and reset of totals |
| 24 | u64 | Hub uptime in ms |

Result codes are 0 success, 1 unknown register, 2 wrong length, 3 invalid
value or command, 4 read-only, 5 save failure, 6 busy, 7 locked by the other interface and 8 no active edit. Reject invalid
writes atomically. No settings or totals change on rejection.

## Live and frozen data

Capture copies the latest completed samples immediately, including their
quality, ages and totals. It never triggers a conversion. Sampling continues.
Each interface has its own write sequence, result and frozen bank. The J11 bank lasts until the next capture or reboot. Before the first
capture, snapshot reads return zero-filled blocks with no valid values.
IDs increment per capture, skipping zero on wrap. Read frozen metadata before
and after a group and accept only matching nonzero IDs and matching sessions.
A reset of totals leaves the existing snapshot intact.

**Metadata** holds session ID (u64 at 0), hub uptime in ms at read or capture
(u64 at 8), snapshot ID (u32 at 16, zero for live), ADC status (u8 at 20)
and output bits (u8 at 21). Use a fresh nonzero session ID at each boundary.

**Every measurement** begins with these fields.

| Offset | Type | Meaning |
| --- | --- | --- |
| 0 | u8 | Bit 0 last attempt valid, bit 1 has a last good value, bit 2 raw data available for the latest attempt, bit 3 stale |
| 1 | u8 | Fault bits 0–5 in order are I/O, open circuit, short circuit, range, uncalibrated and power off |
| 2 | u16 | Per-channel sample sequence, incremented on every successful measurement, including unchanged values |
| 4 | u32 | Age of last good reading in ms, saturated at 0xFFFFFFFE. Use 0xFFFFFFFF when none exists. |

Version 1.1 uses previously reserved bytes for freshness. Compare the sequence
with the previous read of the same channel in the same session. Equal numbers
mean no new successful sample, subject to rollover every 65536 samples.
Read operations never consume data. A channel is stale when it has never
reported a good value or its age reaches twice the configured interval.
J14 uses the temperature interval. Staleness alone leaves the last result
and validity intact. An actual fault clears validity immediately. Check
the channel flags for frozen data because the status mask always refers
to live readings.

On failure clear valid, set applicable fault bits, and retain the last good
converted value. Age continues increasing for live data. A frozen age stays
at its capture value. Never interpret a missing reading as zero. At startup
clear both validity and history until the first good sample. Raw ADC counts
can still diagnose an open or short. Clear raw availability if no count was
obtained. A healthy ADC response alone does not validate a probe.

**Analog** blocks contain the latest raw ADS1015 count (i32 at 8, signed
12-bit result after removing alignment bits) and last good converted value
(i32 at 12). T1–T8 use millidegrees Celsius. J14 uses mV. For example,
`64 96 00 00` represents 38.500 °C. U7 covers T1–T4 and U8 covers T5–T8
at ±2.048 V. U1 covers J14 at ±4.096 V with physical inputs limited to
0–3.3 V.

**Flow** blocks contain the last good mean rate (u32 mL/min at 8), its actual
window length (u32 ms at 12), cumulative rising edges (u64 at 16), and
session volume (u64 µL at 24). Round rates to nearest. Keep fractional
volume between updates. A powered, calibrated meter can report a valid zero.
Power off invalidates the rate and stops accumulation. Resume with a new
window. The raw flag covers pulse count availability independently of rate.

Count pulses even if the factor is unknown. In that case set uncalibrated
and exclude those pulses from converted totals. When a factor changes,
account for pending pulses using the previous factor first, then start a new
window. Never rescale previous volume or reset pulses on calibration changes.
A flow window with N edges, factor K pulses/L and duration D ms contributes
N/K litres at a mean rate of 60000 × N/(K × D) L/min.

## Writable fields

Readback uses the same layout as writes, padded to 32 bytes. Validate the
whole payload before applying it. The following are v1 defaults and bounds.

| ID | Fields in wire order | Defaults and valid values |
| --- | --- | --- |
| 50 | Temperature interval, flow window in ms (two u32) | 1000 each, 100–60000 each |
| 51 | Output mask (u8) | 0 at boot. Bits 0–2 enable meter rail, LED A and LED B. Reject other bits. LED polarity is handled by the hub. |
| 60–67 | R25 in Ω (u32), beta in K (u32), correction in m°C (i32) | 10000, 3950, 0. R25 1–1000000, beta 1–10000, correction ±20000 |
| 68–6A | Thousandths of a pulse per litre (u32) | 0 means uncalibrated. 288 pulses/L encodes as 288000. Verify each actual meter before use. |
| 70–73 | Gain multiplier in ppm (u32), offset in µV (i32) | 1000000 and 0. Gain 500000–1500000, offset ±500000. Apply gain before adding offset. |

Thermistor conversion uses the board's 10 kΩ divider and nominal 2.048 V
excitation. Apply the temperature correction after beta conversion. Never
evaluate the divider formula at a rail. See the [hardware notes](../../devices/ble-sensor-node/pcb/tub-sensor-hub/README.md).
Calibration and intervals take effect in RAM on acceptance. A subsequent
measurement uses the new settings. The output mask is always temporary.

| Command byte | Effect |
| --- | --- |
| 01 | Capture the latest completed data |
| 02 | Save calibration and intervals together to nonvolatile storage. On failure keep the previous saved set and current RAM values. |
| 03 | Clear all three session pulse and volume totals, start new windows and change session ID. Leave controller history alone. |
| 04 | Restore factory calibration and intervals in RAM only. Keep outputs and accumulated totals. |
| 05 | Renew the current edit for 60 seconds |
| 06 | Cancel the edit and restore pre-edit settings |

## Edit ownership

The first valid calibration, interval or restore-defaults write acquires
a 60-second lock for J11 or [BLE](ble.md). Both interfaces see the active
RAM values. Further accepted edits by the owner restart the timer.
Only the owner can renew, cancel or save. A successful save releases the
lock. A failed save leaves it active until expiration or cancellation.
Check owner bits separately from the dirty flag, even after writing
identical values.

Expiration, cancellation or disconnection of a BLE owner restores the
previous RAM settings and releases the lock. J11 uses expiration to
recover from controller loss. Calibration rollback affects future pulses
only. Reads, snapshots, outputs and totals resets remain available during
an edit and never extend it. Rollback leaves those operations intact.

On reboot load the last successful save or factory settings when none exists.
Unsaved changes, including restored defaults, disappear. No command saves
implicitly. No hub historical storage is required.
