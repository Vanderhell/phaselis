# ESP32-S3 device validation — rm_sector_quantize_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated C implementation was compiled and uploaded. Arduino reports 278,455 bytes program storage and 21,436 bytes global/static RAM. The harness returns the sector index and cycle count and checks that zero-count and null-output errors preserve the sentinel.

## Differential test

Three deterministic runs were compared with the independent Python arbitrary-precision product/rounding oracle. Each includes 65,536 reduced phase/count pairs, eight directed zero/seam/tie/invalid cases, and 50,000 seeded full-width phase/count tuples with null output cases.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3699c0de | 115,544 | 0 | 35.22 | 6,240 |
| 0x3699c0df | 115,544 | 0 | 36.02 | 4,149 |
| 0x3699c0e0 | 115,544 | 0 | 33.59 | 6,238 |
| Total | 346,632 | 0 | — | 6,240 |

Mean latency was 0.140–0.150 microseconds at 240 MHz. Maximum observed is not a WCET guarantee. Exact half-bin ties round toward increasing phase and the rounded seam maps back to sector zero, as specified.

## Embedded use

Useful for nearest-bin heading/encoder quantization with arbitrary sector counts, including non-power-of-two counts, without floating point. The multiply uses a widened product and is stateless. Choose the smaller fixed 8/16-sector helpers when counts are known; use floor phase-to-tick mapping when ties should not round upward, and use explicit boundaries for nonuniform sectors. A one-off call can use the direct checked expression if the same contract is maintained.
