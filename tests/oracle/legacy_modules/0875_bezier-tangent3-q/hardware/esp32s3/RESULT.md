# ESP32-S3 result: rm_bezier_tangent3_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point cubic Bezier analytic derivative. Returns slope per normalized segment parameter, not per second or physical distance.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 282,148 outputs matched an independent exact Python integer/rational derivative oracle: four full t=0..65536 sweeps and 20,000 seeded full-width control tuples.
- Host and device suites assert full range [-196605,196605]. This follows because each adjacent control difference is in [-65535,65535], the weighted terms form a convex combination, and the derivative scales it by 3. Endpoint cases attain both extrema.
- Null output and t=65537 were rejected preserving output. All valid cases matched nearest-even rounding exactly.
- Strict GCC host suite passed 374,712,065 reduced-grid cases and 300,000 seeded full-width cases, with explicit extreme endpoint tests. Clang and clang-cl strict source compilation passed.
- ASan/UBSan linking unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- 110 cycles/call (~0.46 us at 240 MHz), averaged across 10,000 calls with alternating extreme controls and a 16-bit query sweep. Includes loop overhead; no allocation.
- Xtensa GCC `-Os`: 248 B `.text`, no literal/data/BSS; reported stack 32 B.
- Complete Arduino image: 310,196 B flash; globals 22,184 B; 352,636 B free heap at startup. Includes runtime and serial test harness.
- Existing host benchmark: 5 million calls in 0.040 s with GCC `-O2`; host timing is not an MCU estimate.

## Embedded usefulness

**Useful when:** actuator trajectory planners derive velocity from a cubic position curve, or geometric path-following needs the analytic tangent without finite differences.

**Not useful when:** a derivative per second is required without segment-duration scaling, only position is needed, finite difference is adequate, or there is no Bezier curve workflow. The result is not normalized direction.

## Alternatives and limitations

This is the derivative companion to candidate 873's cubic Bezier value. It returns a wider signed slope value; it does not normalize the tangent, convert to physical units, or manage multi-segment continuity. Caller scales by segment duration or distance.
