<p align="center"><img src="assets/banner.svg" alt="Phaselis"></p>

# Phaselis

[![CI](https://github.com/Vanderhell/phaselis/actions/workflows/ci.yml/badge.svg)](https://github.com/Vanderhell/phaselis/actions/workflows/ci.yml)

Phase representation, phase wrapping, angular mappings, and periodic calculations.

## Capabilities

The library provides independent C functions for the operations represented by its public headers. Functions are intended for deterministic use in embedded and systems code; consult the API reference for exact mathematical definitions, ranges, and failure behavior.

- C99 implementation with caller-owned inputs, outputs, and state
- Separate source translation units for selective integration
- No required operating-system service or dynamic allocation
- Integer representations include Q16.16 radians, Q0.32 turns, Q1.30 vectors/quaternions, and integer timer/tick values

## API areas

- Angle wrapping, circular spans, and sector mapping
- Phase/tick conversion and phase unwrapping
- Complex and vector operations, tilt, and quaternion normalization
- Stepper conversion, stopping distance, RPM, and timestamp age

## Quick start

```c
#include <phaselis/tick_to_phase_q.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t phase;
    if (!phaselis_tick_to_phase_q(250u, 1000u, &phase)) return 1;
    printf("phase = 0x%08" PRIx32 " turns (Q0.32)\n", phase);
    return 0;
}
```

The buildable version is in [`examples/quick_start.c`](examples/quick_start.c).

## Build and test

```sh
cmake -S . -B build -DPHASELIS_BUILD_TESTS=ON -DPHASELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

For CMake integration, link `Phaselis::Phaselis` (or add this repository with `add_subdirectory`). After installation, use `find_package(Phaselis CONFIG REQUIRED)` and link the same target. To build the example, configure with `-DPHASELIS_BUILD_EXAMPLES=ON`. For direct source integration, include the corresponding `<phaselis/...>` header, compile its matching `src/*.c` file, and add `include/` to the search path. The tested host toolchains are GCC, Clang and MSVC in Debug and Release.

## Validation status

The repository's host CI workflow is available from the [Actions page](https://github.com/Vanderhell/phaselis/actions). Local strict host builds currently pass for GCC, Clang, and MSVC in Debug and Release (86/86 CTest tests per configuration). Clang ASan/UBSan pass the 24 root test programs with all library implementation units linked; preserved module tests are not instrumented. Direct tests invoke all 31 callable APIs, while a complete independent mathematical audit remains in progress. Historical module tests are preserved and enabled from `tests/oracle/legacy_modules/`. ESP32-S3 API-level validation for the current source revision: **HW NOT VERIFIED**. Per-function cycles and isolated flash, static RAM, and stack measurements: **NOT MEASURED**. See [Testing](docs/TESTING.md), [Audit](docs/AUDIT.md), and [Performance](docs/PERFORMANCE.md) for evidence and limits.

## Documentation

- [API reference](docs/API_REFERENCE.md)
- [Functional guide](docs/FAMILY_GUIDE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Testing](docs/TESTING.md)
- [Performance](docs/PERFORMANCE.md)

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
