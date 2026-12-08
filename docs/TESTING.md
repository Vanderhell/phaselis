# Testing

## Build and run

The library test suite is registered with CTest. A strict Release build can be configured and run with:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DPHASELIS_BUILD_TESTS=ON -DPHASELIS_STRICT_WARNINGS=ON
cmake --build build --config Release --parallel
ctest --test-dir build --config Release --output-on-failure
```

Use a separate build directory for Debug builds. With a single-configuration generator, set CMAKE_BUILD_TYPE to Debug or Release at configure time. With a multi-configuration generator, select the configuration with --config for build and -C for CTest.

Test cases are maintained in the tests directory. Optional extended or compiler-specific test targets are controlled by the CMake options documented in the root CMakeLists.txt.

## Direct-call coverage and sanitizer validation ? 2026-12-08

- Direct API call scan: 31/31 public callable functions are called from test source compiled into a CTest-registered executable. This records direct call coverage; it is not branch or exhaustive correctness coverage.
- Sanitizers: MSYS2 Clang 22.1.7, Debug, `-fsanitize=address,undefined` ? configure, build and all registered CTest tests passed.
- Host matrix: GCC 16.1.0 and Clang 22.1.8 (Windows GNU target), Debug and Release; MSVC 19.42.34444.0, Debug and Release ? configure, build and CTest passed.


## ESP32-S3 hardware validation ? 2026-12-08

- Result: `PHASELIS_HW_ALL_PASS`, 17/17 registered test programs passed; first failed test index 0.
- Target: ESP32-S3 revision v0.2 at 240 MHz.
- Toolchain: ESP-IDF v5.5.1, Xtensa GCC 14.2.0; build used `-O3` with test checks active via `-UNDEBUG`. Embedded B?zier profiles were enabled for bounded device runtime.
- The tests included more than one million polar/phase pairs, 100,441 complex rotations, 100,000 seeded phase/LUT vectors, and 200,201 hypot3 checks.
- Only the application image was flashed.
