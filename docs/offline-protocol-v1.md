# Offline logical-message contract v1.0 (draft)

This host-only prototype maps the field order in common/PurikProtocol.h and the heartbeat payload in common/PurikMessages.h to explicit little-endian bytes. It does not assert that existing firmware emits this representation. Never serialize native C++ struct memory: compiler padding is not a wire contract.

| Offset | Field | Type |
| --- | --- | --- |
| 0 | protocol major | u8 |
| 1 | protocol minor | u8 |
| 2 | node ID | u16 |
| 4 | sensor ID | u16 |
| 6 | sensor class | u8 |
| 7 | message type | u8 |
| 8 | schema version | u8 |
| 9 | flags | u8 |
| 10 | sequence | u32 |
| 14 | timestamp ms | u32 |
| 18 | payload length | u16 |

Heartbeat only: node ID nonzero, sensor ID 0, system class 5, type 3, schema 1, flags 0. Payload: uptime ms (u32), present count (u8), registered driver count (u8). Total 26 bytes. Timestamp is node-local, not UTC; wrap/reset semantics are not yet specified. Unsupported versions/types and invalid lengths are rejected. Other payloads, RF fragmentation, time synchronization and hardware interoperability remain unspecified.

Run from repository root:

    python -m unittest discover -s tests/unit -v

Run from uno-q-ground-station/linux:

    python -m receiver.replay ../../tests/fixtures/heartbeat.synthetic.jsonl

Fixtures are synthetic, not measurements.
