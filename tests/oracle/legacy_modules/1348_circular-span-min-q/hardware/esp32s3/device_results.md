# ESP32-S3 validation: `rm_circular_span_min_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; firmware invokes the isolated C implementation.
- Harness footprint: 280,883 bytes flash; 21,508 bytes globals. The function's fixed local residue array is 256 bytes; host GCC reported 304 bytes static stack.
- Three repeated runs checked output digests from an independent sorted-set/clockwise-gap Python oracle. Firmware also checked output bounds.

## Results

| Workload per execution | Arrays | Input values | Mean cycles/array | Mean time/array | Maximum observed |
|---|---:|---:|---:|---:|---:|
| 4,096 seeded full-width arrays, lengths 1–64 | 4,096 | 133,120 | 5,504.53 | 22.94 us | 15,594 cycles |
| Six structured wrap/duplicate/cluster/even-spacing patterns at lengths 1–64 | 384 | 12,480 | 4,040.59 | 16.84 us | 21,230 cycles |

All 13,440 arrays (436,800 total input values) matched over three runs. Stable hashes were `0x22BB8597` and `0x4AD6FBF1`; invalid results and output-range violations: zero. Maximum observed calls were 15,594 and 21,230 cycles (about 65 and 88 us). Timing includes function-call and cycle-counter overhead; observed maxima are not WCET guarantees. This operation is stateless.

## Embedded use and cost

Useful to summarize a bounded heading cluster or angular calibration set while handling wraparound and duplicate samples. The ESP32-S3 cost is about 17–23 us for the measured sets, with a bounded 256-byte local array and O(n²) insertion sort up to 64 values. This fits low-rate diagnostics/calibration but can be too expensive for a tight control interrupt or larger sample cap. A sorted upstream source or a maintained circular data structure may be more appropriate when this summary is needed frequently.

## Verification

GCC strict C99/analyzer C tests, independent Python differential arrays, Clang-CL `/W4 /WX`, Arduino/Xtensa build/upload, and all 13,440 board/oracle comparisons passed. ASan/UBSan are unavailable in the MinGW toolchain, as recorded in the candidate result.
