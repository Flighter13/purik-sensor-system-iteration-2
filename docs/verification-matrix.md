# Verification matrix

| ID | Method | Evidence | Status |
| --- | --- | --- | --- |
| SW-001 | Unit tests | tests/unit/test_offline.py | Passed host tests, 2026-12-02 |
| SW-002 | Golden vector | tests/fixtures/heartbeat.synthetic.jsonl | Passed host tests, 2026-12-02 |
| SW-003 | Offline replay | receiver/replay.py | Passed host tests, 2026-12-02 |
| SW-004 | Registry tests | tests/unit/test_offline.py | Passed host tests, 2026-12-02 |
| SW-005 | Inspection | Synthetic fixture labels | Implemented |
| SW-006 | Bench test | bench-log-2026-11-01.md, November 27 entries | Failed; deferred |
| SW-007 | Cross-platform integration | Not available | Planned |

Host-only results must not be interpreted as evidence of radio delivery or live sensor performance.
