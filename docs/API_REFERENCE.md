# Phaselis API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **31**. Candidate source packages assigned: **24**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_angle_add_wrap_q`

- Header: `include/pc_angle_add_wrap_q.h`
- Declaration: `bool pc_angle_add_wrap_q(int32_t a_q16, int32_t b_q16, int32_t *sum_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1323_angle-add-wrap-q_pc_angle_add_wrap_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_angle_midpoint_q`

- Header: `include/pc_angle_midpoint_q.h`
- Declaration: `bool pc_angle_midpoint_q(int32_t a_q16, int32_t b_q16, int32_t *midpoint_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1325_angle-midpoint-q_pc_angle_midpoint_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_angle_sector_center_q`

- Header: `include/pc_angle_sector_center_q.h`
- Declaration: `bool pc_angle_sector_center_q(uint32_t sector_index, uint32_t sector_count, uint32_t *center_phase_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1332_angle-sector-center-q_pc_angle_sector_center_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_angle_sub_wrap_q`

- Header: `include/pc_angle_sub_wrap_q.h`
- Declaration: `bool pc_angle_sub_wrap_q(int32_t a_q16, int32_t b_q16, int32_t *difference_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1324_angle-sub-wrap-q_pc_angle_sub_wrap_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_angle_wrap_signed_q`

- Header: `include/pc_angle_wrap_signed_q.h`
- Declaration: `bool pc_angle_wrap_signed_q(int32_t angle_q16, int32_t *wrapped_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1321_angle-wrap-signed-q_pc_angle_wrap_signed_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_angle_wrap_unsigned_q`

- Header: `include/pc_angle_wrap_unsigned_q.h`
- Declaration: `bool pc_angle_wrap_unsigned_q(int32_t angle_q16, int32_t *wrapped_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1322_angle-wrap-unsigned-q_pc_angle_wrap_unsigned_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_axis_angle_small_q`

- Header: `include/pc_axis_angle_small_q.h`
- Declaration: `bool pc_axis_angle_small_q(const int32_t axis_q1_30[3],int32_t angle_rad_q16_16, int32_t quaternion_q1_30[4]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1393_axis-angle-small-q_pc_axis_angle_small_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bearing2_q`

- Header: `include/roundmath/pc_bearing2_q.h`
- Declaration: `bool pc_bearing2_q(int32_t origin_x, int32_t origin_y, int32_t target_x, int32_t target_y, uint32_t *bearing_turns_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_bearing2_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bezier_tangent2_q`

- Header: `include/pc_bezier_tangent2_q.h`
- Declaration: `bool pc_bezier_tangent2_q(int16_t p0,int16_t p1,int16_t p2,uint32_t t,int32_t*out_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0874_bezier-tangent2-q_pc_bezier_tangent2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bezier_tangent3_q`

- Header: `include/pc_bezier_tangent3_q.h`
- Declaration: `bool pc_bezier_tangent3_q(int16_t p0,int16_t p1,int16_t p2,int16_t p3,uint32_t t,int32_t*out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0875_bezier-tangent3-q_pc_bezier_tangent3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_circular_span_min_q`

- Header: `include/pc_circular_span_min_q.h`
- Declaration: `bool pc_circular_span_min_q(const int32_t *angles_q16, uint8_t count, pc_circular_span_min_q_result *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1348_circular-span-min-q_pc_circular_span_min_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cosine_similarity3_q15_experiment`

- Header: `include/pc_cosine_similarity3_q15.h`
- Declaration: `bool pc_cosine_similarity3_q15_experiment(int32_t ax,int32_t ay,int32_t az, int32_t bx,int32_t by,int32_t bz, int32_t *cosine_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1121_cosine-similarity-q_pc_cosine_similarity3_q15.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_from_polar_q`

- Header: `include/pc_cpx_from_polar_q.h`
- Declaration: `bool pc_cpx_from_polar_q(int32_t radius, uint32_t phase_turns_q0_32, pc_cpx_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3295_cpx-from-polar-q_pc_cpx_from_polar_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_phase_unwrap_q`

- Header: `include/pc_cpx_phase_unwrap_q.h`
- Declaration: `bool pc_cpx_phase_unwrap_q(pc_cpx_q sample, pc_cpx_phase_unwrap_state_q *state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3311_cpx-phase-unwrap-q_pc_cpx_phase_unwrap_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_rotate_q`

- Header: `include/roundmath/pc_cpx_rotate_q.h`
- Declaration: `bool pc_cpx_rotate_q(const pc_cpx_q *input, uint32_t angle_turns_q0_32, pc_cpx_q *output);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_cpx_rotate_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_dds_index_to_phase_u32`

- Header: `include/pc_dds_index_to_phase_u32.h`
- Declaration: `bool pc_dds_index_to_phase_u32(uint32_t index, uint32_t count, uint32_t *phase_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3385_dds-index-to-phase-u32_pc_dds_index_to_phase_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_mod_phase_unwrap_i32`

- Header: `include/roundmath/mod_phase_unwrap_i32.h`
- Declaration: `bool pc_mod_phase_unwrap_i32(uint32_t previous, uint32_t current, int32_t *delta);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_mod_phase_unwrap_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_phase3_unbalance_q_experiment`

- Header: `include/pc_phase3_unbalance_q_experiment.h`
- Declaration: `bool pc_phase3_unbalance_q_experiment(uint32_t phase_a, uint32_t phase_b, uint32_t phase_c, uint32_t *out_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2704_phase3-unbalance-q_pc_phase3_unbalance_q_experiment.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_div_round_even`

- Header: `include/roundmath/q_div_round_even.h`
- Declaration: `bool pc_q_div_round_even(int32_t a, int32_t b, unsigned fractional_bits, int32_t *quotient);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_q_div_round_even.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_hypot3`

- Header: `include/roundmath/q_hypot3.h`
- Declaration: `bool pc_q_hypot3(int32_t x, int32_t y, int32_t z, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_q_hypot3.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_normalize_vector3_experiment`

- Header: `include/roundmath/normalize_vector3.h`
- Declaration: `bool pc_q_normalize_vector3_experiment(int32_t x,int32_t y,int32_t z,int32_t *x_q15,int32_t *y_q15,int32_t *z_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_q_normalize_vector3.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quat_normalize_q`

- Header: `include/roundmath/quat_normalize_q.h`
- Declaration: `bool pc_quat_normalize_q(const int32_t input_q1_30[4], int32_t output_q1_30[4]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_quat_normalize_q.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rpm_from_ticks_q`

- Header: `include/pc_rpm_from_ticks_q.h`
- Declaration: `bool pc_rpm_from_ticks_q(uint32_t timer_hz, uint32_t period_ticks, uint32_t counts_per_revolution, uint32_t *rpm_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0351_rpm-from-ticks-q_pc_rpm_from_ticks_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sector_angle_center_q`

- Header: `include/pc_sector_angle_center_q.h`
- Declaration: `bool pc_sector_angle_center_q(uint32_t start_turns_q0_32, uint32_t end_turns_q0_32, uint32_t *center_turns_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3681_sector-angle-center-q_pc_sector_angle_center_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sector_quantize_q`

- Header: `include/pc_sector_quantize_q.h`
- Declaration: `bool pc_sector_quantize_q(uint32_t phase_turns_q0_32, uint32_t sector_count, uint32_t *sector_index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3699_sector-quantize-q_pc_sector_quantize_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sine_lut_interp_q`

- Header: `include/pc_sine_lut_interp_q.h`
- Declaration: `bool pc_sine_lut_interp_q(const int32_t *table,uint32_t count,uint32_t phase_q0_32,int32_t *value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0468_sine-lut-interp-q_pc_sine_lut_interp_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_stepper_steps_from_angle_i32`

- Header: `include/pc_stepper_steps_from_angle_i32.h`
- Declaration: `bool pc_stepper_steps_from_angle_i32(int32_t angle_q16_16_degrees,uint32_t steps_per_revolution,int32_t *steps);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1466_stepper-steps-from-angle-i32_pc_stepper_steps_from_angle_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_stepper_stop_distance_steps_u32`

- Header: `include/pc_stepper_stop_distance_steps_u32.h`
- Declaration: `bool pc_stepper_stop_distance_steps_u32(int32_t velocity_q16_16_steps_per_s, int32_t deceleration_q16_16_steps_per_s2, uint32_t *steps);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2770_stepper-stop-distance-steps-u32_pc_stepper_stop_distance_steps_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_tick_to_phase_q`

- Header: `include/pc_tick_to_phase_q.h`
- Declaration: `bool pc_tick_to_phase_q(uint32_t tick, uint32_t ticks_per_cycle, uint32_t *phase_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0170_tick-to-phase-q_pc_tick_to_phase_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_tilt_angle_q`

- Header: `include/pc_tilt_angle_q.h`
- Declaration: `bool pc_tilt_angle_q(const int32_t vector_q1_30[3], uint32_t *tilt_turns_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1386_tilt-angle-q_pc_tilt_angle_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_time_since_timestamp_u64`

- Header: `include/pc_time_since_timestamp_u64.h`
- Declaration: `bool pc_time_since_timestamp_u64(uint64_t now, uint64_t timestamp, uint64_t *age);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4235_time-since-timestamp-u64_pc_time_since_timestamp_u64.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

## Declarations not implemented in this project

These headers are retained as dependency or provenance artifacts. They are not counted as this project's callable API until a corresponding implementation is included and linked.

- `pc_cartesian_to_polar_q` — `include/roundmath/pc_cartesian_to_polar_q.h`; no definition found under this project's `src/`.

- `pc_distance_to_stop_q` — `include/roundmath/pc_distance_to_stop_q.h`; no definition found under this project's `src/`.

- `pc_phase_to_tick_u32` — `include/roundmath/phase_to_tick_u32.h`; no definition found under this project's `src/`.
