# Functional guide

Phaselis groups operations that map values onto periodic angular or phase domains, plus closely related vector and stepper calculations.

## Angles and sectors

`angle_*`, `sector_*`, and `circular_span_min_q` wrap, combine, quantize, or summarize angular intervals. Several functions use signed Q16.16 radians; sector APIs use unsigned Q0.32 turns. These representations are not interchangeable without conversion.

## Phase and periodic signals

`tick_to_phase_q`, `dds_index_to_phase_u32`, and `mod_phase_unwrap_i32` map integer positions to a phase ring or compute a shortest signed delta. `sine_lut_interp_q` interpolates caller-provided periodic table data. A modulo phase delta is not a general absolute-time comparison.

## Vectors, complex values, and quaternions

`bearing2_q`, `q_hypot3`, vector normalization, tilt, complex rotation/phase conversion, and quaternion normalization work on caller-provided fixed-point values. Their scale and approximation details are documented per API; experimental suffixes are retained where their validation/contract status is not fully resolved.

## Motion and timing

Stepper conversion/stopping-distance, RPM-from-ticks, and timestamp-age APIs support motion-control calculations. The timestamp-age function uses ordinary non-wrapping `uint64_t` timestamps, not modular timer arithmetic.

For exact signatures and public-header guarantees, see [API Reference](API_REFERENCE.md). Direct tests are not equivalent to full numerical oracle coverage; see [Testing](TESTING.md) and [Audit](AUDIT.md).
