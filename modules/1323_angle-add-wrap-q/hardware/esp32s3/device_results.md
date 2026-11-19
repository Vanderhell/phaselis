# ESP32-S3 validation: `rm_angle_add_wrap_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; firmware invokes the isolated candidate C implementation.
- Harness footprint: 280,771 bytes flash; 21,508 bytes globals.
- Three repeated device runs compared outputs to arbitrary-precision Python oracle digests. The long-run workload also checked every in-place accumulator update against an independently accumulated exact integer sum.

## Results

| Workload per execution | Calls | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|
| Exhaustive ordered pairs from `[-128,127]²` | 65,536 | 115.54 | 0.4814 us | 1,405 cycles |
| 256 extreme/period boundary pairs + 200,000 seeded full-width pairs | 200,256 | 130.96 | 0.5457 us | 1,402 cycles |
| One million sequential in-place accumulator updates | 1,000,000 | 130.15 | 0.5423 us | 1,263 cycles |

All three runs matched every output: 3,797,376 device results and zero long-run mismatches. Digests stayed `0xB69092C5`, `0x246667C2`, and `0xC4DC4E26`. Long-run means were 130.13–130.18 cycles/update (0.5422–0.5424 us). The sequence includes repeated `INT32_MIN`, `INT32_MAX`, ±1 and seeded full-width deltas, with `sum_q16` aliasing the first operand. Timing includes function-call and cycle-counter overhead; observed maxima are not WCET guarantees.

## Embedded use and cost

Useful when firmware adds arbitrary signed Q16.16 radian angles and needs one canonical signed period without 32-bit signed overflow. The ESP32-S3 cost is about 0.54 us/update at 240 MHz, making it appropriate for ordinary control or sensor-fusion code, not a tight interrupt path. Callers already using unsigned phase accumulation can avoid conversion and use their native phase representation. The operation is stateless; the million-update run demonstrates that repeated in-place composition matches exact accumulated arithmetic.

## Verification

GCC strict C11/analyzer property tests, 265,761 exact Python differential pairs, Clang-CL `/W4 /WX`, Arduino/Xtensa build/upload, all 3,797,376 device/oracle outputs, and three million exact long-run accumulator checks passed. ASan/UBSan are unavailable in the MinGW toolchain, as noted in the candidate result.
