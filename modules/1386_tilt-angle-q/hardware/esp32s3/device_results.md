# ESP32-S3 validation: `rm_tilt_angle_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU set to 240 MHz.
- Toolchain: Arduino CLI 1.4.1, ESP32 core 3.3.10; production tilt, bearing, and hypot routines.
- Test firmware footprint: 279,503 bytes flash and 21,436 bytes globals.
- Independent Python double-precision oracle: `atan2(hypot(x,y),z)`, rounded to unsigned Q0.32 turns. Each run streamed 19,924 vectors: directed axes, 4,912 exhaustive nonzero vectors in `[-8,8]^3`, and 15,000 seeded full-domain vectors, plus zero and two out-of-range cases. Accepted error limit: 24 phase codes. Rejected calls had to preserve the output sentinel.

## Results

| Run | Vectors | Valid | Expected rejects | Mismatches | Maximum error | Mean cycles / valid call | Mean time | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 19,924 | 19,921 | 3 | 0 | 6 codes | 4,940.36 | 20.5848 us | 10,252 cycles |
| 2 | 19,924 | 19,921 | 3 | 0 | 6 codes | 4,945.80 | 20.6075 us | 8,887 cycles |
| 3 | 19,924 | 19,921 | 3 | 0 | 6 codes | 4,951.58 | 20.6316 us | 8,588 cycles |

All 59,772 streamed cases passed. Three expected invalid vectors per run were rejected, including zero and both out-of-range vectors, with the sentinel unchanged. Maximum observed latency is not a WCET guarantee.

## Host and toolchain checks

- GCC 16.1 strict C99, warnings-as-errors, `-fanalyzer`: production test and differential driver passed.
- C tests covered nulls, +Z/-Z, horizontal axes, tiny vectors, output preservation on failure, output range, and 10,000 seeded valid inputs.
- Independent host differential: 19,921 vectors passed; max error 6 codes, including 4,912 exhaustive lattice inputs and 15,000 seeded full-domain values.
- Clang-CL `/std:c11 /W4 /WX` source compilation passed. Link/run could not be performed because the Windows CRT libraries `libcmt.lib` and `oldnames.lib` are missing.
- Arduino/Xtensa compile and upload passed. ASan/UBSan unavailable because the installed MinGW toolchain has no `libasan`/`libubsan` libraries.
- One host benchmark run for 100k calls: 10 ms fixed point vs 3 ms double `atan2`/`hypot`; this does not predict embedded floating-point speed.

## Embedded use and cost

Useful for a scalar over-tilt alarm, leveling check, or low-rate sensor/machine diagnostic when an integer vector is already available and deterministic bounded execution is desired. At about 20.6 us per call on this ESP32-S3 it may be too slow for a tight high-rate control loop. If only a coarse threshold is needed, compare components or dot products instead; if fast FPU is available, floating point may be cheaper. The USB transport is outside the measured function interval.
