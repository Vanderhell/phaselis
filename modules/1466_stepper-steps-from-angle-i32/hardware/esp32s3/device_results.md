# ESP32-S3 device results

- Primitive: `rm_stepper_steps_from_angle_i32` (ACCEPTED), signed Q16.16 degree command to calibrated integer step count.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,619 bytes flash and 21,436 bytes globals.
- Three runs each checked 30,528 inputs (91,584 total) against an independent exact-integer nearest-even oracle. All successful results and atomic failure sentinels matched. Each run correctly rejected 19,308 zero-SPR or unrepresentable extreme tuples.
- Corpus included exact half ties and adjacent numerator codes (positive/negative), signed int32 endpoints, zero and typical angles, common step/microstep/gear ratios, 20,000 full-width seeded tuples, and 10,000 bounded motion commands.
- Mean latency was 1.5200, 1.5136, and 1.5156 us; maximum observed cycles 4,966, 7,269, and 4,980. The larger isolated maximum is a target scheduling/interrupt outlier; mean indicates about 1.5 us for this workload.
- Arduino/Xtensa compile/upload passed. Existing host evidence: strict GCC+analyzer and Clang, 150,508 exact Fraction differential cases, production boundary tests. MSVC and ASan/UBSan unavailable.
- Useful in stepper command conversion/calibration where the caller supplies consistent signed degrees and effective steps per revolution. Not a planner or pulse generator; caller must handle mechanical limits, direction policy, and pulse timing.
