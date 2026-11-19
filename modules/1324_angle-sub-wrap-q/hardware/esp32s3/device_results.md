# ESP32-S3 validation: `rm_angle_sub_wrap_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; firmware invokes the isolated candidate C implementation.
- Harness footprint: 280,775 bytes flash; 21,508 bytes globals.
- Three repeated device runs compared output digests to arbitrary-precision Python. Each one-million-step run also checked every aliased accumulator result against an independently accumulated exact integer difference.

## Results

| Workload per execution | Calls | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|
| Exhaustive ordered pairs from `[-128,127]²` | 65,536 | 114.67 | 0.4778 us | 1,391 cycles |
| 256 extreme/period boundary pairs + 200,000 seeded full-width pairs | 200,256 | 129.81 | 0.5409 us | 1,402 cycles |
| One million sequential in-place wrapped subtractions | 1,000,000 | 129.13 | 0.5381 us | 1,262 cycles |

All three runs matched 3,797,376 outputs with zero long-run mismatches. Stable digests were `0x1A1C63C5`, `0x10822146`, and `0x2427BA61`. The repeated sequence includes `INT32_MIN`, `INT32_MAX`, ±1 and seeded full-width deltas; the accumulator aliases the first input. Long-run means were 129.13–129.16 cycles/update (0.5381 us). Timing includes function-call and cycle-counter overhead, and observed maxima are not WCET guarantees.

## Embedded use and cost

Useful for signed Q16.16 angle differences in motor, steering, robotics, or sensor-fusion code when either input may be any `int32_t`, including `INT32_MIN`. Widening before subtraction avoids the undefined behavior of negating that value. The ESP32-S3 cost is about 0.54 us per update at 240 MHz. Unsigned phase representations can be cheaper when already native to the application; this helper provides the project's signed radian interval. It has no internal state; the long-run test checks repeated in-place composition against exact integer arithmetic.

## Verification

GCC strict C11/analyzer properties, 265,761 exact Python differential pairs, Clang-CL `/W4 /WX`, Arduino/Xtensa build/upload, all 3,797,376 device/oracle outputs, and three million exact long-run accumulator checks passed. ASan/UBSan are unavailable in the MinGW toolchain, as noted in the candidate result.
