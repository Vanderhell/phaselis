# Phaselis API reference

Phaselis exposes a namespaced C99 API for angular, phase, trigonometric, quaternion, and stepper calculations. Declarations are taken from self-contained public headers. Contract statements are limited to documented behavior; an omitted guarantee is not implied.

Callable public APIs: **31**. `phaselis_cpx_q` is a public value type, not a callable API.

## `phaselis_angle_add_wrap_q`

- Header: `include/phaselis/angle_add_wrap_q.h`
- Declaration: `phaselis_angle_add_wrap_q(int32_t a_q16, int32_t b_q16, int32_t *sum_q16);`
- Adds signed Q16.16 radian codes in int64 and wraps the sum to the raw interval `[-205887, 205888)` (period 411775). A null result returns false without writing; output may alias either scalar input.
- Direct test source(s): `tests/angle_add_wrap_q_driver.c`

## `phaselis_angle_midpoint_q`

- Header: `include/phaselis/angle_midpoint_q.h`
- Declaration: `phaselis_angle_midpoint_q(int32_t a_q16, int32_t b_q16, int32_t *midpoint_q16);`
- Returns the floor-rounded shortest-arc midpoint of two signed Q16.16 radian codes, using the raw wrap interval `[-205887, 205888)`. A null output returns false without writing.
- Direct test source(s): `tests/angle_midpoint_q_driver.c`

## `phaselis_angle_sector_center_q`

- Header: `include/phaselis/angle_sector_center_q.h`
- Declaration: `phaselis_angle_sector_center_q(uint32_t sector_index, uint32_t sector_count, uint32_t *center_phase_q0_32);`
- Returns the nearest Q0.32 turn code for the center phase `(sector_index + 1/2) / sector_count`. Requires nonnull output, nonzero count, and `sector_index < sector_count`; invalid calls return false without changing output. Integer rounding is nearest, ties-to-even.
- Direct test source(s): `tests/angle_sector_center_q_driver.c`, `tests/angle_sector_center_q_test_properties.c`

## `phaselis_angle_sub_wrap_q`

- Header: `include/phaselis/angle_sub_wrap_q.h`
- Declaration: `phaselis_angle_sub_wrap_q(int32_t a_q16, int32_t b_q16, int32_t *difference_q16);`
- Subtracts signed Q16.16 radian codes in int64 and wraps the difference to `[-205887, 205888)` (period 411775). A null result returns false without writing; output may alias either scalar input.
- Direct test source(s): `tests/angle_sub_wrap_q_driver.c`

## `phaselis_angle_wrap_signed_q`

- Header: `include/phaselis/angle_wrap_signed_q.h`
- Declaration: `phaselis_angle_wrap_signed_q(int32_t angle_q16, int32_t *wrapped_q16);`
- Wraps a signed Q16.16 radian code to `[-205887, 205888)` using period 411775. A null output returns false without writing.
- Direct test source(s): `tests/angle_wrap_signed_q_driver.c`, `tests/angle_wrap_signed_q_test_properties.c`

## `phaselis_angle_wrap_unsigned_q`

- Header: `include/phaselis/angle_wrap_unsigned_q.h`
- Declaration: `phaselis_angle_wrap_unsigned_q(int32_t angle_q16, int32_t *wrapped_q16);`
- Wraps a signed Q16.16 radian code to the nonnegative raw interval `[0, 411775)` using period 411775. A null output returns false without writing.
- Direct test source(s): `tests/angle_wrap_unsigned_q_driver.c`

## `phaselis_axis_angle_small_q`

- Header: `include/phaselis/axis_angle_small_q.h`
- Declaration: `phaselis_axis_angle_small_q(const int32_t axis_q1_30[3],int32_t angle_rad_q16_16, int32_t quaternion_q1_30[4]);`
- Forms and normalizes a scalar-first Q1.30 quaternion from a first-order small axis-angle delta. The signed angle is Q16.16 radians with absolute raw value at most 655; the Q1.30 axis must be within 2 integer codes of unit magnitude and each component in `[-2^30, 2^30]`. Null pointers, invalid axis/angle, or failed helper arithmetic return false before writing the four outputs.
- Direct test source(s): `tests/axis_angle_small_q_driver.c`

## `phaselis_bearing2_q`

- Header: `include/phaselis/bearing2_q.h`
- Declaration: `phaselis_bearing2_q(int32_t origin_x, int32_t origin_y, int32_t target_x, int32_t target_y, uint32_t *bearing_turns_q0_32);`
- Returns the counterclockwise bearing from `(origin_x, origin_y)` to `(target_x, target_y)` as an approximate Q0.32 turn phase, computed by integer CORDIC. Coincident points map to phase zero. A null output returns false without writing; widened coordinate differences cover the full int32 endpoint range.
- Direct test source(s): `tests/direct_api_edges.c`

## `phaselis_bezier_tangent2_q`

- Header: `include/phaselis/bezier_tangent2_q.h`
- Declaration: `phaselis_bezier_tangent2_q(int16_t p0,int16_t p1,int16_t p2,uint32_t t,int32_t*out_q15);`
- Computes the derivative of a quadratic B?zier curve at normalized parameter `t_q0_16` in `[0, 65536]`, returning the tangent in the input coordinate scale. Uses signed integer arithmetic with nearest-even division. Null output or out-of-range `t` returns false without writing.
- Direct test source(s): `tests/bezier_tangent2_q_test.c`

## `phaselis_bezier_tangent3_q`

- Header: `include/phaselis/bezier_tangent3_q.h`
- Declaration: `phaselis_bezier_tangent3_q(int16_t p0,int16_t p1,int16_t p2,int16_t p3,uint32_t t,int32_t*out);`
- Computes the derivative of a cubic B?zier curve at normalized parameter `t_q0_16` in `[0, 65536]`, returning the tangent in the input coordinate scale. Uses signed widened integer intermediates with nearest-even division. Null output or out-of-range `t` returns false without writing.
- Direct test source(s): `tests/bezier_tangent3_q_test.c`

## `phaselis_circular_span_min_q`

- Header: `include/phaselis/circular_span_min_q.h`
- Declaration: `phaselis_circular_span_min_q(const int32_t *angles_q16, uint8_t count, phaselis_circular_span_min_q_result *result);`
- Finds the minimum-width circular arc containing 1..64 signed Q16.16 radian codes, using period 411775 raw codes. Returns start/end on the selected forward arc and its raw-code width; equal-width choices use the smallest signed start. Null pointers or invalid count return false without changing the result.
- Direct test source(s): `tests/circular_span_min_q_driver.c`, `tests/circular_span_min_q_test_properties.c`

## `phaselis_cosine_similarity3_q15_experiment`

- Header: `include/phaselis/cosine_similarity3_q15_experiment.h`
- Declaration: `phaselis_cosine_similarity3_q15_experiment(int32_t ax,int32_t ay,int32_t az, int32_t bx,int32_t by,int32_t bz, int32_t *cosine_q15);`
- Computes a Q15 cosine estimate for two nonzero int32 3D vectors by normalizing both to Q15, taking the dot product, and clamping the result to `[-32768, 32768]`. A null output, zero vector, or failed normalization returns false without writing output. Accuracy is limited by the intermediate Q15 normalization; no global error bound is claimed.
- Direct test source(s): `tests/direct_api_edges.c`

## `phaselis_cpx_from_polar_q`

- Header: `include/phaselis/cpx_from_polar_q.h`
- Declaration: `phaselis_cpx_from_polar_q(int32_t radius, uint32_t phase_turns_q0_32, phaselis_cpx_q *result);`
- Converts a nonnegative signed int32 radius and an unsigned Q0.32 turn phase into same-scale signed int32 real/imaginary components using the local CORDIC rotation. Rejects negative radius or null output; a rotation result that cannot fit int32 also fails. The output is assigned only after the temporary result succeeds, so failure preserves it.
- Direct test source(s): `tests/cpx_from_polar_q_from_polar.c`

## `phaselis_cpx_phase_unwrap_q`

- Header: `include/phaselis/cpx_phase_unwrap_q.h`
- Declaration: `phaselis_cpx_phase_unwrap_q(phaselis_cpx_q sample, phaselis_cpx_phase_unwrap_state_q *state);`
- Maintains continuous approximate Q0.32 turn phase for nonzero complex samples. State must be zero-initialized. The first valid sample initializes it; later samples add the shortest signed modular phase delta. A zero vector, invalid initialized flag, antipodal transition, null state, or int64 accumulation overflow fails without modifying state.
- Direct test source(s): `tests/cpx_phase_unwrap_q_differential.c`, `tests/cpx_phase_unwrap_q_test_phase_unwrap.c`

## `phaselis_cpx_rotate_q`

- Header: `include/phaselis/cpx_rotate_q.h`
- Declaration: `phaselis_cpx_rotate_q(const phaselis_cpx_q *input, uint32_t angle_turns_q0_32, phaselis_cpx_q *output);`
- Rotates same-scale signed int32 complex components counterclockwise by unsigned Q0.32 turns using fixed-point CORDIC.
- Returns false for null input/output or when a rounded result cannot fit int32; failure preserves output. Exact input/output aliasing is supported.
- Direct test source(s): `tests/cpx_rotate_q_differential.c`, `tests/direct_api_edges.c`; the differential corpus contains 100,000 seeded full-range cases and boundary/axis cases against long-double sine/cosine references, with a measured maximum component error of at most 64 raw codes on that corpus (not a global bound).

## `phaselis_dds_index_to_phase_u32`

- Header: `include/phaselis/dds_index_to_phase_u32.h`
- Declaration: `phaselis_dds_index_to_phase_u32(uint32_t index, uint32_t count, uint32_t *phase_q0_32);`
- Maps `index` in `[0, count)` to the start phase of an equal-width bin using `floor(index * 2^32 / count)`. Requires nonnull output and nonzero count; invalid inputs return false and preserve output.
- Direct test source(s): `tests/direct_api_edges.c`

## `phaselis_mod_phase_unwrap_i32`

- Header: `include/phaselis/mod_phase_unwrap_i32.h`
- Declaration: `phaselis_mod_phase_unwrap_i32(uint32_t previous, uint32_t current, int32_t *delta);`
- Returns the unique shortest signed modular difference `current - previous` over the 32-bit phase circle. The exact antipode (`0x80000000`) is ambiguous and returns false; a null output also returns false. Failure leaves output unchanged.
- Direct test source(s): `tests/direct_api_edges.c`

## `phaselis_phase3_unbalance_q_experiment`

- Header: `include/phaselis/phase3_unbalance_q_experiment.h`
- Declaration: `phaselis_phase3_unbalance_q_experiment(uint32_t phase_a, uint32_t phase_b, uint32_t phase_c, uint32_t *out_q16);`
- Computes the maximum phase magnitude deviation fraction `max_i |3*phase_i - (a+b+c)| / (a+b+c)` as unsigned Q16.16 using nearest-even rounding. Requires nonzero total and nonnull output; invalid inputs return false without changing output. Inputs are unsigned magnitudes; the result is a ratio, not an angle.
- Direct test source(s): `tests/direct_api_edges.c`

## `phaselis_q_div_round_even`

- Header: `include/phaselis/q_div_round_even.h`
- Declaration: `phaselis_q_div_round_even(int32_t a, int32_t b, unsigned fractional_bits, int32_t *quotient);`
- Computes `(a * 2^fractional_bits) / b` as int32 with nearest-even rounding, including negative values. Requires `b != 0`, `fractional_bits` in `[0,31]`, and nonnull output. If the rounded quotient is outside int32, returns false and preserves output.
- Direct test source(s): `tests/direct_api_edges.c`

## `phaselis_q_hypot3`

- Header: `include/phaselis/q_hypot3.h`
- Declaration: `phaselis_q_hypot3(int32_t x, int32_t y, int32_t z, int32_t *out);`
- Computes the nearest-even integer Euclidean norm `sqrt(x*x + y*y + z*z)` for same-scale signed int32 inputs. Returns false for a null output or if the rounded norm exceeds `INT32_MAX`; failure leaves output unchanged. Squaring and summation use widened unsigned intermediates.
- Direct test source(s): `tests/direct_api_edges.c`

## `phaselis_q_normalize_vector3_experiment`

- Header: `include/phaselis/q_normalize_vector3_experiment.h`
- Declaration: `phaselis_q_normalize_vector3_experiment(int32_t x,int32_t y,int32_t z,int32_t *x_q15,int32_t *y_q15,int32_t *z_q15);`
- Normalizes a nonzero signed int32 3D vector to three Q15 components using widened integer norm and nearest-even component division. Requires three nonnull, pairwise-distinct output pointers; invalid pointers, zero input, or failed intermediate calculation return false without writes. The current API is explicitly marked experimental; its observed component accuracy is corpus-dependent and no global error bound is claimed.
- Direct test source(s): `tests/direct_api_edges.c`

## `phaselis_quat_normalize_q`

- Header: `include/phaselis/quat_normalize_q.h`
- Declaration: `phaselis_quat_normalize_q(const int32_t input_q1_30[4], int32_t output_q1_30[4]);`
- Normalizes a four-component scalar-first signed Q1.30 quaternion into Q1.30. Zero input or null pointers return false without writes. The implementation stages all output components before storing, so exact in-place normalization is supported; component scaling and square-root division use integer arithmetic.
- Direct test source(s): `tests/direct_api_edges.c`

## `phaselis_rpm_from_ticks_q`

- Header: `include/phaselis/rpm_from_ticks_q.h`
- Declaration: `phaselis_rpm_from_ticks_q(uint32_t timer_hz, uint32_t period_ticks, uint32_t counts_per_revolution, uint32_t *rpm_q16);`
- Computes Q16 RPM as `timer_hz * 60 * 65536 / (period_ticks * counts_per_revolution)` with nearest-even rounding. Requires nonzero period and counts-per-revolution and a nonnull result. Returns false if the rounded value exceeds uint32; output is unchanged on failure.
- Direct test source(s): `tests/rpm_from_ticks_q_test.c`

## `phaselis_sector_angle_center_q`

- Header: `include/phaselis/sector_angle_center_q.h`
- Declaration: `phaselis_sector_angle_center_q(uint32_t start_turns_q0_32, uint32_t end_turns_q0_32, uint32_t *center_turns_q0_32);`
- Returns the midpoint of the counterclockwise Q0.32 phase arc from `start_turns_q0_32` to `end_turns_q0_32`, where the unsigned subtraction defines the forward span modulo one turn. The midpoint is `start + floor(span/2)` modulo 2^32. Only a null output is invalid; failure preserves output.
- Direct test source(s): `tests/direct_api_edges.c`

## `phaselis_sector_quantize_q`

- Header: `include/phaselis/sector_quantize_q.h`
- Declaration: `phaselis_sector_quantize_q(uint32_t phase_turns_q0_32, uint32_t sector_count, uint32_t *sector_index);`
- Selects the nearest of `sector_count` equal Q0.32-turn sectors. Halfway ties round toward increasing phase; the seam result equal to `sector_count` wraps to index zero. Requires nonzero count and nonnull output; invalid calls preserve output.
- Direct test source(s): `tests/direct_api_edges.c`

## `phaselis_sine_lut_interp_q`

- Header: `include/phaselis/sine_lut_interp_q.h`
- Declaration: `phaselis_sine_lut_interp_q(const int32_t *table,uint32_t count,uint32_t phase_q0_32,int32_t *value);`
- Contract: Uniform periodic table interpolation at position `phase_q0_32 * count / 2^32`, wrapping the final sample to the first. Requires count > 0 and count valid table entries. Rounds nearest, ties-to-even. NULL pointers or zero count fail without changing output.
- Direct test source(s): `tests/direct_api_edges.c`, `tests/phaselis_sine_lut_interp_q_differential.c`

## `phaselis_stepper_steps_from_angle_i32`

- Header: `include/phaselis/stepper_steps_from_angle_i32.h`
- Declaration: `phaselis_stepper_steps_from_angle_i32(int32_t angle_q16_16_degrees,uint32_t steps_per_revolution,int32_t *steps);`
- Converts signed Q16.16 degrees to signed whole steps using `angle * steps_per_revolution / (360 * 65536)` and nearest-even rounding. Requires nonzero steps-per-revolution and nonnull output. Returns false if the rounded result cannot fit int32; failure preserves output.
- Direct test source(s): `tests/stepper_steps_from_angle_i32_driver.c`

## `phaselis_stepper_stop_distance_steps_u32`

- Header: `include/phaselis/stepper_stop_distance_steps_u32.h`
- Declaration: `phaselis_stepper_stop_distance_steps_u32(int32_t velocity_q16_16_steps_per_s, int32_t deceleration_q16_16_steps_per_s2, uint32_t *steps);`
- Returns the conservative ceiling of `velocity^2 / (2 * deceleration)` in whole steps, interpreting velocity and deceleration as Q16.16 steps/s and steps/s^2. Zero velocity returns zero even for nonpositive deceleration. For nonzero velocity, deceleration must be positive; null output, invalid deceleration, or a result above uint32 returns false without changing output.
- Direct test source(s): `tests/stepper_stop_distance_steps_u32_compare_composition.c`

## `phaselis_tick_to_phase_q`

- Header: `include/phaselis/tick_to_phase_q.h`
- Declaration: `phaselis_tick_to_phase_q(uint32_t tick, uint32_t ticks_per_cycle, uint32_t *phase_q0_32);`
- Maps a valid tick in `[0, ticks_per_cycle)` to an unsigned Q0.32 turn phase by computing `ceil(tick * 2^32 / ticks_per_cycle)`. Requires nonzero cycle length and nonnull output; invalid inputs return false without changing output. This implementation uses ceiling quantization.
- Direct test source(s): `tests/tick_to_phase_q_test_exhaustive.c`

## `phaselis_tilt_angle_q`

- Header: `include/phaselis/tilt_angle_q.h`
- Declaration: `phaselis_tilt_angle_q(const int32_t vector_q1_30[3], uint32_t *tilt_turns_q0_32);`
- Returns the directed angle from +Z to a signed Q1.30 3D vector as unsigned Q0.32 turns. Each component must lie in `[-2^30, 2^30]`; the zero vector and null pointers fail without modifying output. Positive/negative Z axes map to 0/half-turn respectively; other vectors use integer norm and bearing helpers.
- Direct test source(s): `tests/tilt_angle_q_driver.c`, `tests/tilt_angle_q_test.c`

## `phaselis_time_since_timestamp_u64`

- Header: `include/phaselis/time_since_timestamp_u64.h`
- Declaration: `phaselis_time_since_timestamp_u64(uint64_t now, uint64_t timestamp, uint64_t *age);`
- Stores ordinary nonwrapping elapsed age `now - timestamp`. A future timestamp or null output returns false without writing. This is absolute uint64 timestamp arithmetic, not modular timer-wrap recovery.
- Direct test source(s): `tests/time_since_timestamp_u64_test_basic.c`
