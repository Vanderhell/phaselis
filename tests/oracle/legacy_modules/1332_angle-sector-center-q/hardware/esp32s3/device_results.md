# ESP32-S3 validation: `rm_angle_sector_center_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; firmware invokes the isolated center helper and production `rm_phase_to_tick_u32`.
- Harness footprint: 280,563 bytes flash; 21,508 bytes globals.
- Three repeated runs checked exact Fraction-oracle output digests and round-tripped every output through the production phase-to-tick helper.

## Results

| Workload per execution | Calls | Round-trip failures | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|---:|
| Every valid sector for counts 1 through 256 | 32,896 | 0 | 226.11 | 0.9421 us | 1,818 cycles |
| 48 boundary count/index pairs + 100,000 seeded full-width valid pairs | 100,048 | 0 | 223.12 | 0.9297 us | 1,380 cycles |

Across all three runs, 398,832 centers matched the independent Python `Fraction` oracle. Stable digests were `0x6A1A92B9` and `0xCB314536`. Every center mapped back to its source sector using the production inverse helper, including counts through `UINT32_MAX`; round-trip failures: zero. Timing includes candidate call and cycle-counter overhead but not inverse mapping, and observed maxima are not WCET guarantees.

## Embedded use and cost

Useful when a scheduler, commutator, table address generator, or sector-based controller needs the Q0.32 phase at the ideal center of an equal-width sector. The candidate takes about 0.93–0.94 us on the 240 MHz ESP32-S3; it performs 64-bit division, so compute once during setup or at low rate instead of in a tight ISR. The returned phase is guaranteed to map back to the selected sector under `rm_phase_to_tick_u32`. It is not the midpoint of the discrete set of phase codes in a bucket; the documented `n=3,k=0` witness distinguishes those contracts.

## Verification

GCC strict C99/analyzer and property tests, 200,000 exact Python Fraction cases, four Python model tests, Clang-CL `/W4 /WX`, Arduino/Xtensa build/upload, and all 398,832 board/oracle/round-trip comparisons passed. ASan/UBSan are unavailable in the MinGW toolchain, as recorded in the candidate result.
