# ESP32-S3 device results: `rm_stepper_stop_distance_steps_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated C implementation is compared with an exact Python integer ceiling model for `velocity² / (2 * deceleration * 65536)`, including zero-speed semantics, invalid nonpositive deceleration, uint32 output limit and null output preservation.
- Each run exhausts every signed int16 velocity at decelerations 1, 2, 65536 and `INT32_MAX` (262,144 cases), tests 112 directed int32/deceleration/null combinations, and adds 50,000 seeded full-width cases.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 312,256 | 0 | 0.78753 µs | 6,506 |
| 2 | 312,256 | 0 | 0.78248 µs | 7,172 |
| 3 | 312,256 | 0 | 0.78961 µs | 6,422 |
| Total | 936,768 | 0 | — | — |

All conservative step counts, overflow rejections, zero-speed cases, invalid-deceleration behavior and failure sentinels matched. Maximum cycles are observed values, not a formal WCET bound.

## Footprint

Complete Arduino serial harness: 278,471 bytes flash and 21,436 bytes global RAM, including runtime and USB serial support. This is not candidate-only cost.

## Purpose and category

Category: stepper motion planning. Computes a conservative whole-step braking distance from Q16.16 velocity and constant positive deceleration.

## Limitations

This is ideal constant-deceleration kinematics only; it omits reaction delay, jerk, torque/load, pulse latency, timer quantization and missed steps. Do not use it as a complete emergency-stop or safety-distance model. Device tests sample full-width int32 pairs beyond the exhaustive reduced sweep; timing is not WCET.
