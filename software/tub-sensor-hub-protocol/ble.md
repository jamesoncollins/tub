# FireBeetle sensor hub BLE v1.2

Scan for **Tub Hub** and service `37c41000-e48b-4824-94f0-f4d6bd2c57ab`.
Advertising announces availability only. One phone or CrowPanel may connect
at a time. J11 remains active. Discover both services after connecting.
Replace xxxx in `37c4xxxx-e48b-4824-94f0-f4d6bd2c57ab` with each hexadecimal
ID below. [hub_ble.h](include/hub_ble.h) provides IDs and NimBLE byte order.

## Monitoring service 1000

All characteristics allow unpaired reads. Poll on demand, typically every
1–2 seconds. There are no notifications. Integers and 32-byte blocks follow
the [register map](register-map.md), including raw data, units and faults.

| ID | Bytes | Value |
| --- | ---: | --- |
| 1001 | 32 | Status 00 with lock bits and bytes 3–5 and 8–15 cleared |
| 1002 | 256 | Temperatures T1–T8, blocks 11–18 |
| 1003 | 96 | Flow 1–3, blocks 19–1B |
| 1004 | 128 | J14 AIN0–3, blocks 1C–1F |
| 1005 | 512 | Metadata and all channels, blocks 10–1F, output byte 21 cleared |

Use 1005 for a coherent poll. Begin each read at offset zero and use GATT
long reads (Read Blob) as needed. The hub holds the bytes for that
characteristic until its next offset-zero read or disconnect. Restart at
zero after an interrupted transfer. Separate characteristics can reflect
different sample times. An unchanged sequence means a repeated sample.
Use the stale mask or channel flags to check age.

## Control service 2000

Access requires authenticated encryption. Pair using LE Secure Connections
with passkey entry and bonding. Derive the six decimal digits from the
factory eFuse **base MAC**. Interpret its last three octets as a big-endian
unsigned integer, take modulo 1,000,000 and pad with leading zeros. The
advertised address may differ. No physical confirmation is required.
Anyone who knows the base MAC can calculate the passkey. Treat this as
limited protection. The hub ignores repeat pairing for an existing bond.

| ID | Access | Bytes | Value |
| --- | --- | ---: | --- |
| 2001 | Read | 148 | Active settings, concatenated without register padding |
| 2002 | Read | 1 | Temporary output mask from 51 |
| 2003 | Write with response | 2–13 | One selector followed by its exact J11 payload |
| 2004 | Read | 32 | Status 00 with BLE completion and snapshot fields |
| 2005 | Read | 512 | BLE frozen bank 30–3F, zero until capture |

Settings offsets are decimal. Bytes 0–7 hold intervals (50), 8–103 hold
eight 12-byte NTC records (60–67), 104–115 hold three 4-byte flow factors
(68–6A) and 116–147 hold four 8-byte analog records (70–73).

Read 2004 before writing 2003. An ATT success queues the request. Poll 2004
until the sequence changes, then check selector and result before continuing.
ATT error 0x80 means busy. Retry after the pending operation completes.
Use selector 80 for commands. A successful 80 01 freezes the latest completed
measurements in 2005. Disconnect clears BLE completion and snapshot state.
J11 keeps its own sequence and snapshot.

Both interfaces share [edit ownership](register-map.md#edit-ownership).
Check the owner before saving. A BLE disconnect rolls back an open BLE
edit. Reads never renew the lease. Output changes and totals resets take
effect independently of settings and survive cancellation of an edit.
