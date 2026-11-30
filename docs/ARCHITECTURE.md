# Architecture and integration

## Layout

- `include/phaselis/`: self-contained public headers and the `phaselis_cpx_q` value type.
- `src/`: one implementation unit per callable API.
- `tests/`: namespaced direct tests; `tests/legacy_include` and `tests/legacy_compat.h` support preserved module test sources only.
- `tests/oracle/legacy_modules/`: preserved original module packages and validation material. They are not installed by the product target.

## Build integration

The explicit CMake source list builds the static `phaselis` target, aliased as `Phaselis::Phaselis`. Tests are opt-in through `PHASELIS_BUILD_TESTS`; strict target-local warnings use `PHASELIS_STRICT_WARNINGS`. Install rules export a `PhaselisConfig.cmake` package for `find_package(Phaselis CONFIG REQUIRED)`.

For direct source integration, include only the headers required by the application and compile the matching implementation units. Public C headers use C++ linkage guards. The library does not require heap allocation or an operating-system service. Per-module dependency and stack analysis remains part of the unfinished full audit.
