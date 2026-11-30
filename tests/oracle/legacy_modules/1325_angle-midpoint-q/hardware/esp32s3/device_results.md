# ESP32-S3 validation: `rm_angle_midpoint_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; firmware invokes the isolated candidate C source.
- Harness footprint: 280,523 bytes flash; 21,500 bytes globals.
- Three repeated serial-triggered runs; independent Python computes circular delta, floor-half, then wrap, and checks endpoint symmetry for each pair.

## Results

| Workload per execution | Calls | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|
| Exhaustive ordered pairs from `[-128,127]²` | 65,536 | 223.12 | 0.9297 us | 1,502 cycles |
| 441 extreme/period/branch-cut pairs + 200,000 seeded full-width pairs | 200,441 | 254.14 | 1.0589 us | 1,531 cycles |

All 797,931 board results matched the independent oracle across three runs. Stable hashes were `0xE28A4A45` and `0xD95028F0`. The oracle also confirmed `mid(a,b) == mid(b,a)` for every tested input. Odd raw differences exercise the floor-half rule, including negative values. Timing includes function-call and cycle-counter overhead; observed maxima are not WCET guarantees. This primitive is stateless.

## Embedded use and cost

Useful when interpolating headings, steering targets, or sensor-fusion angles along the shorter circular arc, especially across the signed branch cut where arithmetic mean is wrong. It takes about 0.93–1.06 us on the 240 MHz ESP32-S3. That is appropriate for ordinary control updates but costly for a tight ISR; an application already using a native phase format may prefer a phase-domain midpoint. This contract chooses deterministic floor for half-LSB midpoints.

## Verification

GCC strict C11/analyzer property tests, 265,825 exact Python differential pairs with symmetry, Clang-CL `/W4 /WX`, Arduino/Xtensa build/upload, and all 797,931 board/oracle results passed. ASan/UBSan are unavailable in the MinGW toolchain, as recorded in the candidate result.
