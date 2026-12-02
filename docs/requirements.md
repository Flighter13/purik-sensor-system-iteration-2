# Software requirements (draft)

Scope: offline verification of the modular sensing architecture. No live radio or aircraft control.

| ID | Requirement | Verification |
| --- | --- | --- |
| SW-001 | Reject truncated, extra-length and unsupported heartbeat messages | Unit tests |
| SW-002 | Preserve node identity and explicit millisecond units | Golden fixture |
| SW-003 | Replay synthetic records without devices or network | Replay test |
| SW-004 | Distinguish duplicate nodes and stale node state | Registry unit tests |
| SW-005 | Clearly label synthetic data and separate it from bench evidence | Fixture review |
| SW-006 | Demonstrate physical wireless delivery | Deferred hardware verification; November tests failed |
| SW-007 | Implement firmware interoperability with agreed serialization | Deferred; draft host contract only |

Capstone scope is subject to UVA faculty and team approval. These are proposed software requirements, not certification criteria.
