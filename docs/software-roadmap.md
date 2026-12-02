# PURiK software roadmap — draft, 2026-12-02

Goal: a reproducible modular sensing testbed and potential foundation for a UVA capstone, subject to faculty approval. Hardware changes are deferred. November RF tests did not verify packet delivery.

| ID | Priority | Proposed task | Acceptance evidence |
| --- | --- | --- | --- |
| P-01 | P0 | Reconcile common/PurikProtocol.h, PurikMessages.h and docs/message-schema.md; document byte order, units, validity and version behavior | Reviewed interface contract and golden vectors |
| P-02 | P0 | Implement host-side decoder in uno-q-ground-station/linux/protocol with malformed-input tests | Automated tests for valid, truncated, invalid-version and invalid-length fixtures |
| P-03 | P0 | Implement offline synthetic sensor fixtures and replay adapter in linux/receiver | Repeatable replay without radio or board; synthetic records explicitly labeled |
| P-04 | P0 | Exercise services/node_registry.py with stale, missing and duplicate node records | Unit tests for lifecycle and invalid input |
| P-05 | P1 | Implement timestamped JSONL/CSV logging and run metadata | Replayed fixtures round-trip with documented units and provenance |
| P-06 | P1 | Add read-only local diagnostics API and dashboard | Displays sample validity, age and missing data from offline fixtures |
| P-07 | P1 | Add host CI and reproducible firmware compile-only jobs | Clean checkout builds and host tests; no flashing |
| P-08 | P2 | Compare offline filtering methods using synthetic scalar sensor signals | Report error, assumptions, sample rate and reproducible plots |
| P-09 | P0 | Maintain requirements-to-test matrix and design decision log | Each requirement has a test, status and evidence reference |

Keep the current board packages and archived experiments separate. Do not represent successful compilation as successful hardware operation. Do not replace failed bench evidence with simulated results.

Capstone candidate: modular sensor interface and verification framework. Define team-owned new design work with faculty; no claim of approved scope or standards conformance.
