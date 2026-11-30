# ESP32-S3 validation: `rm_angle_wrap_unsigned_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; firmware invokes the isolated candidate C source.
- Harness footprint: 280,319 bytes flash; 21,500 bytes globals.
- Three repeated serial-triggered executions compared every output with Python's Euclidean modulo.

## Results

| Workload per execution | Calls | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|
| Exhaustive input interval `[-500000, 500000]` | 1,000,001 | 16.57 | 0.0691 us | 1,079 cycles |
| 16 extrema/period boundary vectors + 100,000 seeded full-width `int32_t` inputs | 100,016 | 16.58 | 0.0691 us | 1,078 cycles |

Across the three runs, all 3,300,051 outputs matched. Exhaustive means were 16.57, 16.58, and 16.56 cycles; seeded means were 16.58, 16.54, and 16.56 cycles. Digests remained `0xFF0081DF` and `0x1F67FC4F`. Outputs stayed in `[0,411775)`, including for `INT32_MIN` and `INT32_MAX`. Timing includes call and cycle-counter overhead; observed maxima are not WCET guarantees. The function is stateless.

## Embedded use and cost

Useful when sensor headings or table lookups need nonnegative Q16.16 radians over the full signed input range. This direct 32-bit modulo implementation averaged about 16.6 cycles (0.069 us) on the 240 MHz ESP32-S3, much less than composing candidate 1321's signed 64-bit wrap plus correction on this target. Use unsigned turn phase instead if the system already represents angles modulo 2^32; this function is specific to the project's Q16.16-radian period of 411775 raw units.

## Verification

GCC strict C11/analyzer property tests, all 600,013 C/Python differential values, the exhaustive 411,775-residue composition check against candidate 1321, Clang-CL `/W4 /WX`, Arduino/Xtensa build/upload, and all 3,300,051 board/oracle results passed. ASan/UBSan are unavailable in the MinGW toolchain, as noted in the candidate result.
