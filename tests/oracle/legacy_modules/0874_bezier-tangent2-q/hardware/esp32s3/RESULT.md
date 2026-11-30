# ESP32-S3 result: rm_bezier_tangent2_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point quadratic Bezier analytic tangent. Returns derivative with respect to normalized segment parameter; it is not scaled per second or per physical distance.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 282,148 outputs matched an independent Python exact integer/rational derivative oracle: four dense t=0..65536 sweeps and 20,000 seeded full-width control triples.
- Full mathematical output range is **[-131070,131070]**: adjacent differences lie in [-65535,65535], their interpolation is a convex combination, and the derivative multiplies that by 2. Endpoint tests attain both bounds. Host and device suites assert the tighter range.
- Null output and t=65537 were rejected preserving output. All valid inputs produced the exact ties-to-even result.
- Strict GCC host suite passed the reduced exhaustive grid plus 300,000 seeded full-width cases, with explicit endpoint extrema. Clang and clang-cl strict source compilation passed.
- ASan/UBSan link unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- 105 cycles/call (~0.44 us at 240 MHz), averaged over 10,000 calls with extreme controls and a 16-bit query sweep. Includes loop overhead; no allocation.
- Xtensa GCC `-Os`: 241 B `.text`, 4 B literals, 0 B data/BSS; reported stack 32 B.
- Complete Arduino image: 310,180 B flash; globals 22,184 B; 352,636 B free heap at startup. Runtime and serial harness are included.
- Existing host benchmark: 5 million calls in 0.026 s with GCC `-O2`; host time is not an MCU estimate.

## Embedded usefulness

**Useful when:** a motor or actuator trajectory needs its normalized Bezier slope for velocity derivation, geometric path processing needs tangent direction, or firmware diagnoses flat curve regions.

**Not useful when:** a derivative per second is needed without scaling by physical segment duration, only curve value is needed, a finite difference suffices, or Bezier curves are not otherwise used. The result is not a normalized direction vector.

## Alternatives and limitations

Candidate 872 evaluates the quadratic Bezier value; this returns its analytic tangent with a wider signed result. Finite differences can derive an approximate tangent from values. Caller must scale by physical duration or distance. Its output range is ±131070 Q15, not ±262140.
