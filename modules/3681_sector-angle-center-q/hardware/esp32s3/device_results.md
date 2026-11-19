# ESP32-S3 device validation — rm_sector_angle_center_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated implementation was compiled and uploaded. Arduino reported 278,431 bytes program storage and 21,436 bytes global/static RAM. A sentinel output verifies null-pointer failure; cycle counts surround the function call.

## Differential test

Three deterministic runs were compared against the independent Python arbitrary-precision modular oracle. Each run checks all 65,536 pairs from the 256-point Q0.32 reduced grid, ten directed wrap/half-turn/equal-endpoint/null cases, and 50,000 seeded full-width uint32 endpoint pairs.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3681c0de | 115,546 | 0 | 27.13 | 3,596 |
| 0x3681c0df | 115,546 | 0 | 28.08 | 4,597 |
| 0x3681c0e0 | 115,546 | 0 | 26.03 | 3,770 |
| Total | 346,638 | 0 | — | 4,597 |

Mean latency was 0.108–0.117 microseconds at 240 MHz. The maximum observed is not a WCET guarantee. Results confirm the directed CCW modular convention; equal endpoints yield zero span, not a full turn, and odd spans round toward the start.

## Embedded use

Useful for fixed-point firmware that needs the midpoint of a directed CCW sensor or angular-histogram sector, including sectors crossing the zero-turn boundary. The operation is allocation-free, stateless, and uses bounded uint32 modular arithmetic. It does not represent clockwise/shortest arcs or distinguish a full circle from equal endpoints. A direct expression is simpler for a one-off use; use floating-point radians where the application already uses floating geometry and its determinism requirements allow it.
