cmake_minimum_required(VERSION 3.20)
project(Phaselis VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(PHASELIS_BUILD_TESTS "Build Phaselis tests" OFF)
option(PHASELIS_STRICT_WARNINGS "Enable strict warnings on Phaselis targets" ON)
option(PHASELIS_BUILD_ARCHIVED_TESTS "Build preserved module oracle tests" ON)
option(PHASELIS_BUILD_EXAMPLES "Build Phaselis examples" OFF)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(PHASELIS_SOURCES
    src/angle_add_wrap_q.c
    src/angle_midpoint_q.c
    src/angle_sector_center_q.c
    src/angle_sub_wrap_q.c
    src/angle_wrap_signed_q.c
    src/angle_wrap_unsigned_q.c
    src/axis_angle_small_q.c
    src/bearing2_q.c
    src/bezier_tangent2_q.c
    src/bezier_tangent3_q.c
    src/circular_span_min_q.c
    src/cosine_similarity3_q15.c
    src/cpx_from_polar_q.c
    src/cpx_phase_unwrap_q.c
    src/cpx_rotate_q.c
    src/dds_index_to_phase_u32.c
    src/mod_phase_unwrap_i32.c
    src/phase3_unbalance_q.c
    src/q_div_round_even.c
    src/q_hypot3.c
    src/q_normalize_vector3.c
    src/quat_normalize_q.c
    src/rpm_from_ticks_q.c
    src/sector_angle_center_q.c
    src/sector_quantize_q.c
    src/sine_lut_interp_q.c
    src/stepper_steps_from_angle_i32.c
    src/stepper_stop_distance_steps_u32.c
    src/tick_to_phase_q.c
    src/tilt_angle_q.c
    src/time_since_timestamp_u64.c)

add_library(phaselis STATIC ${PHASELIS_SOURCES})
add_library(Phaselis::Phaselis ALIAS phaselis)
set_target_properties(phaselis PROPERTIES EXPORT_NAME Phaselis)
target_compile_features(phaselis PUBLIC c_std_99)
target_include_directories(phaselis PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

if(PHASELIS_STRICT_WARNINGS)
  if(MSVC)
    target_compile_options(phaselis PRIVATE /W4 /WX)
  else()
    target_compile_options(phaselis PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()

install(TARGETS phaselis EXPORT PhaselisTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/phaselis DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT PhaselisTargets FILE PhaselisTargets.cmake NAMESPACE Phaselis::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Phaselis)
configure_package_config_file(cmake/PhaselisConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/PhaselisConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Phaselis)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/PhaselisConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/PhaselisConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/PhaselisConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Phaselis)

if(PHASELIS_BUILD_EXAMPLES)
  add_executable(phaselis_quick_start examples/quick_start.c)
  target_link_libraries(phaselis_quick_start PRIVATE Phaselis::Phaselis)
  target_compile_features(phaselis_quick_start PRIVATE c_std_99)
  if(PHASELIS_STRICT_WARNINGS)
    if(MSVC)
      target_compile_options(phaselis_quick_start PRIVATE /W4 /WX)
    else()
      target_compile_options(phaselis_quick_start PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
  endif()
endif()

if(PHASELIS_BUILD_TESTS)
  enable_testing()
  file(GLOB PHASELIS_PUBLIC_HEADERS CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/include/phaselis/*.h")
  file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "")
  foreach(header IN LISTS PHASELIS_PUBLIC_HEADERS)
    get_filename_component(header_name "${header}" NAME)
    get_filename_component(stem "${header}" NAME_WE)
    set(header_source "${CMAKE_CURRENT_BINARY_DIR}/generated/header_${stem}.c")
    file(WRITE "${header_source}"
         "#include <phaselis/${header_name}>\nint main(void) { return 0; }\n")
    set(header_target "phaselis_header_${stem}")
    add_executable(${header_target} "${header_source}")
    target_link_libraries(${header_target} PRIVATE Phaselis::Phaselis)
    target_compile_features(${header_target} PRIVATE c_std_99)
    add_test(NAME "Phaselis_header_${stem}" COMMAND ${header_target})
    file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp"
         "#include <phaselis/${header_name}>\n")
  endforeach()
  file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp"
       "int main() { uint32_t phase = 0; return phaselis_tick_to_phase_q(1u, 4u, &phase) && phase == UINT32_C(0x40000000) ? 0 : 1; }\n")
  include(CheckLanguage)
  check_language(CXX)
  if(CMAKE_CXX_COMPILER)
    enable_language(CXX)
    add_executable(phaselis_all_headers_cpp
        "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp")
    target_link_libraries(phaselis_all_headers_cpp PRIVATE Phaselis::Phaselis)
    if(PHASELIS_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options(phaselis_all_headers_cpp PRIVATE /W4 /WX)
      else()
        target_compile_options(phaselis_all_headers_cpp PRIVATE -Wall -Wextra -Wpedantic -Werror)
      endif()
    endif()
    add_test(NAME Phaselis_all_headers_cpp COMMAND phaselis_all_headers_cpp)
  endif()

  file(GLOB PHASELIS_TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c")
  foreach(test_source IN LISTS PHASELIS_TEST_SOURCES)
    get_filename_component(stem "${test_source}" NAME_WE)
    string(SHA1 test_hash "${test_source}")
    string(SUBSTRING "${test_hash}" 0 12 test_id)
    set(test_target "phaselis_test_${test_id}")
    add_executable(${test_target} "${test_source}")
    target_link_libraries(${test_target} PRIVATE Phaselis::Phaselis)
    if(stem STREQUAL "cpx_rotate_q_differential" AND UNIX)
      target_link_libraries(${test_target} PRIVATE m)
    endif()
    target_compile_features(${test_target} PRIVATE c_std_99)
    if(PHASELIS_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options(${test_target} PRIVATE /W4 /WX /UNDEBUG)
        target_compile_definitions(${test_target} PRIVATE _CRT_SECURE_NO_WARNINGS)
      else()
        target_compile_options(${test_target} PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
      endif()
    endif()
    add_test(NAME "Phaselis_${stem}_${test_id}" COMMAND ${test_target})
  endforeach()

  if(PHASELIS_BUILD_ARCHIVED_TESTS)
    set(PHASELIS_API_DEFINITIONS
      pc_angle_add_wrap_q=phaselis_angle_add_wrap_q
      pc_angle_midpoint_q=phaselis_angle_midpoint_q
      pc_angle_sector_center_q=phaselis_angle_sector_center_q
      pc_angle_sub_wrap_q=phaselis_angle_sub_wrap_q
      pc_angle_wrap_signed_q=phaselis_angle_wrap_signed_q
      pc_angle_wrap_unsigned_q=phaselis_angle_wrap_unsigned_q
      pc_axis_angle_small_q=phaselis_axis_angle_small_q
      pc_bearing2_q=phaselis_bearing2_q
      pc_bezier_tangent2_q=phaselis_bezier_tangent2_q
      pc_bezier_tangent3_q=phaselis_bezier_tangent3_q
      pc_circular_span_min_q=phaselis_circular_span_min_q
      pc_circular_span_min_q_result=phaselis_circular_span_min_q_result
      pc_cosine_similarity3_q15=phaselis_cosine_similarity3_q15
      pc_cosine_similarity3_q15_experiment=phaselis_cosine_similarity3_q15
      pc_cpx_from_polar_q=phaselis_cpx_from_polar_q
      pc_cpx_phase_unwrap_q=phaselis_cpx_phase_unwrap_q
      pc_cpx_phase_unwrap_state_q=phaselis_cpx_phase_unwrap_state_q
      pc_cpx_q=phaselis_cpx_q
      pc_cpx_rotate_q=phaselis_cpx_rotate_q
      pc_dds_index_to_phase_u32=phaselis_dds_index_to_phase_u32
      pc_mod_phase_unwrap_i32=phaselis_mod_phase_unwrap_i32
      pc_phase3_unbalance_q=phaselis_phase3_unbalance_q
      pc_phase3_unbalance_q_experiment=phaselis_phase3_unbalance_q
      pc_q_div_round_even=phaselis_q_div_round_even
      pc_q_hypot3=phaselis_q_hypot3
      pc_q_normalize_vector3=phaselis_q_normalize_vector3
      pc_q_normalize_vector3_experiment=phaselis_q_normalize_vector3
      pc_quat_normalize_q=phaselis_quat_normalize_q
      pc_rpm_from_ticks_q=phaselis_rpm_from_ticks_q
      pc_sector_angle_center_q=phaselis_sector_angle_center_q
      pc_sector_quantize_q=phaselis_sector_quantize_q
      pc_sine_lut_interp_q=phaselis_sine_lut_interp_q
      pc_stepper_steps_from_angle_i32=phaselis_stepper_steps_from_angle_i32
      pc_stepper_stop_distance_steps_u32=phaselis_stepper_stop_distance_steps_u32
      pc_tick_to_phase_q=phaselis_tick_to_phase_q
      pc_tilt_angle_q=phaselis_tilt_angle_q
      pc_time_since_timestamp_u64=phaselis_time_since_timestamp_u64)
    file(GLOB_RECURSE PHASELIS_ARCHIVED_TESTS CONFIGURE_DEPENDS
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules/*/tests/*.c")
    foreach(test_source IN LISTS PHASELIS_ARCHIVED_TESTS)
      file(READ "${test_source}" test_contents)
      if(test_contents MATCHES "pc_distance_to_stop_q")
        # This archived test belongs to a different owning API family.
        continue()
      endif()
      file(RELATIVE_PATH relative_test "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules" "${test_source}")
      string(SHA1 test_hash "${relative_test}")
      string(SUBSTRING "${test_hash}" 0 12 test_id)
      set(test_target "phaselis_archived_${test_id}")
      add_executable(${test_target} "${test_source}")
      target_link_libraries(${test_target} PRIVATE Phaselis::Phaselis)
      target_include_directories(${test_target} BEFORE PRIVATE
          "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_include"
          "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules")
      target_compile_definitions(${test_target} PRIVATE ${PHASELIS_API_DEFINITIONS})
      target_compile_features(${test_target} PRIVATE c_std_99)
      if(PHASELIS_STRICT_WARNINGS)
        if(MSVC)
          target_compile_options(${test_target} PRIVATE /W4 /WX /UNDEBUG)
          target_compile_definitions(${test_target} PRIVATE _CRT_SECURE_NO_WARNINGS)
        else()
          target_compile_options(${test_target} PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
        endif()
      endif()
      add_test(NAME "Phaselis_archived_${test_id}" COMMAND ${test_target})
    endforeach()
  endif()
endif()
