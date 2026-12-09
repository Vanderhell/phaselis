set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/angle_sector_center_q_test_properties.c"
"${ROOT}/tests/angle_wrap_signed_q_test_properties.c"
"${ROOT}/tests/bezier_tangent2_q_test.c"
"${ROOT}/tests/bezier_tangent3_q_test.c"
"${ROOT}/tests/circular_span_min_q_test_properties.c"
"${ROOT}/tests/cpx_from_polar_q_from_polar.c"
"${ROOT}/tests/cpx_phase_unwrap_q_differential.c"
"${ROOT}/tests/cpx_phase_unwrap_q_test_phase_unwrap.c"
"${ROOT}/tests/cpx_rotate_q_differential.c"
"${ROOT}/tests/direct_api_edges.c"
"${ROOT}/tests/phaselis_sine_lut_interp_q_differential.c"
"${ROOT}/tests/q_hypot3_differential.c"
"${ROOT}/tests/rpm_from_ticks_q_test.c"
"${ROOT}/tests/stepper_stop_distance_steps_u32_compare_composition.c"
"${ROOT}/tests/tick_to_phase_q_test_exhaustive.c"
"${ROOT}/tests/tilt_angle_q_test.c"
"${ROOT}/tests/time_since_timestamp_u64_test_basic.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/angle_add_wrap_q.c"
"${ROOT}/src/angle_midpoint_q.c"
"${ROOT}/src/angle_sector_center_q.c"
"${ROOT}/src/angle_sub_wrap_q.c"
"${ROOT}/src/angle_wrap_signed_q.c"
"${ROOT}/src/angle_wrap_unsigned_q.c"
"${ROOT}/src/axis_angle_small_q.c"
"${ROOT}/src/bearing2_q.c"
"${ROOT}/src/bezier_tangent2_q.c"
"${ROOT}/src/bezier_tangent3_q.c"
"${ROOT}/src/circular_span_min_q.c"
"${ROOT}/src/cosine_similarity3_q15.c"
"${ROOT}/src/cpx_from_polar_q.c"
"${ROOT}/src/cpx_phase_unwrap_q.c"
"${ROOT}/src/cpx_rotate_q.c"
"${ROOT}/src/dds_index_to_phase_u32.c"
"${ROOT}/src/mod_phase_unwrap_i32.c"
"${ROOT}/src/phase3_unbalance_q.c"
"${ROOT}/src/q_div_round_even.c"
"${ROOT}/src/q_hypot3.c"
"${ROOT}/src/q_normalize_vector3.c"
"${ROOT}/src/quat_normalize_q.c"
"${ROOT}/src/rpm_from_ticks_q.c"
"${ROOT}/src/sector_angle_center_q.c"
"${ROOT}/src/sector_quantize_q.c"
"${ROOT}/src/sine_lut_interp_q.c"
"${ROOT}/src/stepper_steps_from_angle_i32.c"
"${ROOT}/src/stepper_stop_distance_steps_u32.c"
"${ROOT}/src/tick_to_phase_q.c"
"${ROOT}/src/tilt_angle_q.c"
"${ROOT}/src/time_since_timestamp_u64.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/angle_sector_center_q_test_properties.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/angle_wrap_signed_q_test_properties.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/bezier_tangent2_q_test.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_2;PC_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/bezier_tangent3_q_test.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_3;PC_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/circular_span_min_q_test_properties.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/cpx_from_polar_q_from_polar.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/cpx_phase_unwrap_q_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/cpx_phase_unwrap_q_test_phase_unwrap.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/cpx_rotate_q_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/direct_api_edges.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/phaselis_sine_lut_interp_q_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/q_hypot3_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/rpm_from_ticks_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/stepper_stop_distance_steps_u32_compare_composition.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/tick_to_phase_q_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/tilt_angle_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/time_since_timestamp_u64_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
