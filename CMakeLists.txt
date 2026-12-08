cmake_minimum_required(VERSION 3.20)
project(Phaselis VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(PHASELIS_BUILD_TESTS "Build Phaselis tests" OFF)
option(PHASELIS_STRICT_WARNINGS "Enable strict warnings on Phaselis targets" ON)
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

endif()
