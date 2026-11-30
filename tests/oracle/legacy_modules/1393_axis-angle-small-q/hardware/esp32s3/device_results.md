# ESP32-S3 validation: `rm_axis_angle_small_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU set to 240 MHz.
- Toolchain: Arduino CLI 1.4.1, ESP32 core 3.3.10; candidate with production Q1.30 hypot and quaternion normalization.
- Harness footprint: 279,527 bytes flash; 21,436 bytes globals.
- Each run streamed 16,318 inputs: all 1,311 signed angle codes on +Z, two directed diagonal axes, 15,000 seeded normalized axes/angles, zero axis, two out-of-range angles, one out-of-range axis component, and one non-unit axis.
- Independent Python double oracle calculated both the normalized first-order model `normalize((1, axis*angle/2))` and exact trigonometric axis-angle quaternion. Limits: 4 Q1.30 codes to the model, 64 codes to exact trig. Reject outputs had to retain sentinels.

## Results

| Run | Inputs | Valid | Expected rejects | Mismatches | Max model error | Max exact error | Mean cycles | Mean time | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 16,318 | 16,313 | 5 | 0 | 1 code | 45 codes | 5,116.95 | 21.3206 us | 14,617 cycles |
| 2 | 16,318 | 16,313 | 5 | 0 | 1 code | 45 codes | 5,101.73 | 21.2572 us | 10,672 cycles |
| 3 | 16,318 | 16,313 | 5 | 0 | 1 code | 45 codes | 5,096.88 | 21.2370 us | 10,144 cycles |

All 48,954 cases passed. Each run rejected the five malformed cases and preserved all four quaternion output sentinels. Maximum observed latency is not a WCET guarantee.

## Host and toolchain checks

- GCC 16.1 strict C99, warnings-as-errors and `-fanalyzer`: test and differential driver passed.
- Clang 22 GNU-target strict C99 test passed.
- Host differential covered 16,313 accepted cases; exhaustive 1,311 signed angles on +Z and 15,000 seeded normalized-axis cases. Maximum model error 1 code and maximum exact-trig difference 45 codes.
- Arduino/Xtensa compile and upload passed. ASan/UBSan unavailable because MinGW lacks `libasan` and `libubsan`.
- Host benchmark evidence varies with compiler optimization: the existing GCC `-Os` million-call run was 272 ms approximate vs 297 ms exact; a new `-O2` million-call run measured 228 ms approximate vs 224 ms exact. Treat the speed gain as unproven and target-dependent.

## Embedded use and cost

This is only potentially useful when a high-rate integer path already has a unit axis, needs a delta below about 0.01 rad, and accepts the measured 45-code maximum error versus exact trig. The measured ESP32-S3 call is about 21.3 us; no exact-conversion device comparison was included, so this does not establish a device speed advantage. Prefer exact axis-angle conversion when precision matters, or the gyro small-angle update when composing directly into an existing orientation. Repeated approximate updates can accumulate drift.
