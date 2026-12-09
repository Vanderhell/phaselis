# Performance and memory

## ESP32-S3 validation firmware

The validation firmware was built with ESP-IDF v5.5.1, Xtensa GCC 14.2.0 and `-O3`, for an ESP32-S3 revision v0.2 at 240 MHz. Its complete app image was 212,336 bytes (0x33d70), including ESP-IDF runtime, test harness and linked Phaselis modules. This is not an isolated library flash measurement.

API cycle observations and linked production-source flash/static RAM contributions are reported in the profile section below. Stack usage was not measured.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). The recorded profile runs applied `-finstrument-functions` to library translation units. The hardware project now exposes this as an opt-in mode (`-D HW_PROFILE_MODE=ON`); normal hardware test builds do not compile profiler hooks or skip profile-only cases. Values are observed cycles per call (mean, minimum and maximum) for calls reached by the profile test set. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.
The table merges the original broad profile with a targeted follow-up for the six previously unreached APIs. The follow-up invoked each missing API 64 times with deterministic representative inputs and skipped the correctness suite to keep profiling bounded. All 31 public APIs now have a traced call; full correctness tests remain in the regular hardware suite.


The uninstrumented validation link map attributes **6351 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `25` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `phaselis_angle_add_wrap_q` | 64 | 147 | 137 | 791 |
| `phaselis_angle_midpoint_q` | 64 | 825 | 799 | 2319 |
| `phaselis_angle_sector_center_q` | 132929 | 247 | 42 | 1718 |
| `phaselis_angle_sub_wrap_q` | 64 | 145 | 135 | 804 |
| `phaselis_angle_wrap_signed_q` | 3200011 | 133 | 132 | 1567 |
| `phaselis_angle_wrap_unsigned_q` | 64 | 58 | 51 | 509 |
| `phaselis_axis_angle_small_q` | 64 | 7945 | 7757 | 18203 |
| `phaselis_bearing2_q` | 310011 | 14314 | 37 | 17909 |
| `phaselis_bezier_tangent2_q` | 4725 | 293 | 291 | 1965 |
| `phaselis_bezier_tangent3_q` | 7226 | 302 | 299 | 2205 |
| `phaselis_circular_span_min_q` | 200262 | 19435 | 45 | 45530 |
| `phaselis_cosine_similarity3_q15` | 2 | 47452 | 46 | 94858 |
| `phaselis_cpx_from_polar_q` | 64 | 14366 | 14211 | 22025 |
| `phaselis_cpx_phase_unwrap_q` | 300010 | 14764 | 40 | 19939 |
| `phaselis_cpx_rotate_q` | 100511 | 14330 | 45 | 23808 |
| `phaselis_dds_index_to_phase_u32` | 2 | 235 | 41 | 430 |
| `phaselis_mod_phase_unwrap_i32` | 300005 | 45 | 40 | 1503 |
| `phaselis_phase3_unbalance_q` | 1 | 3680 | 3680 | 3680 |
| `phaselis_q_div_round_even` | 11 | 412 | 46 | 2143 |
| `phaselis_q_hypot3` | 110195 | 1114 | 49 | 3301 |
| `phaselis_q_normalize_vector3` | 3 | 43358 | 39743 | 49243 |
| `phaselis_quat_normalize_q` | 1 | 10961 | 10961 | 10961 |
| `phaselis_rpm_from_ticks_q` | 32776 | 247 | 48 | 1633 |
| `phaselis_sector_angle_center_q` | 1 | 324 | 324 | 324 |
| `phaselis_sector_quantize_q` | 1 | 616 | 616 | 616 |
| `phaselis_sine_lut_interp_q` | 100019 | 87 | 41 | 1992 |
| `phaselis_stepper_steps_from_angle_i32` | 64 | 137 | 108 | 1976 |
| `phaselis_stepper_stop_distance_steps_u32` | 362246 | 206 | 40 | 1713 |
| `phaselis_tick_to_phase_q` | 2096133 | 235 | 37 | 1711 |
| `phaselis_tilt_angle_q` | 10008 | 16013 | 46 | 20954 |
| `phaselis_time_since_timestamp_u64` | 5 | 152 | 36 | 593 |
