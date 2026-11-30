# Testing Phaselis

## Build and run

Tests are optional when Phaselis is consumed as a dependency. Enable them explicitly for repository validation:

```sh
cmake -S . -B build -DPHASELIS_BUILD_TESTS=ON -DPHASELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Release validation uses the same commands with a Release build directory and configuration. Test targets explicitly undefine `NDEBUG` so legacy assertions remain active in optimized builds. The added direct edge test uses explicit checks independent of `assert`.

## Current direct coverage

- Public callable APIs: 31.
- Direct call sites located in enabled root or preserved module test programs: 31/31.
- Root test programs: 24, including `tests/direct_api_edges.c`.
- Preserved module test programs registered by CTest: 29; one archived test for an operation owned outside this API surface is not registered.
- Public-header checks: 32 independent C translation units and one combined C++ translation unit.
- Total CTest entries in the current configuration: 86.

Direct-call presence establishes that each API is invoked by an automated test. It does not by itself establish full semantic or numerical coverage. `direct_api_edges.c` adds independent expected-value checks and failure-preservation cases for the 13 APIs previously lacking a located direct test.

The original module packages and their validation sources are preserved under `tests/oracle/legacy_modules/`. CMake registers their applicable test programs from that location; this preserves the test evidence without shipping the historical packages as production modules. The archived package copy is retained in the PrimitiveCore internal research archive.

## Executed checks

| Toolchain | Configuration | Result |
|---|---|---|
| GCC 16.1.0 | Debug, strict warnings | PASS, 86/86 CTest |
| GCC 16.1.0 | Release, strict warnings | PASS, 86/86 CTest |
| Clang 22.1.8 (Windows GNU target) | Debug, strict warnings | PASS, 86/86 CTest |
| Clang 22.1.8 (Windows GNU target) | Release, strict warnings | PASS, 86/86 CTest |
| MSVC 19.42.34444 | Debug, strict warnings | PASS, 86/86 CTest |
| MSVC 19.42.34444 | Release, strict warnings | PASS, 86/86 CTest |
| AddressSanitizer | Clang 22.1.8 / MSVC ABI | PASS, 24/24 root test programs, all 31 implementation units linked |
| UndefinedBehaviorSanitizer | Clang 22.1.8 / MSVC ABI | PASS, 24/24 root test programs, all 31 implementation units linked |

The sanitizer runs were built with Clang's MSVC-compatible driver under the Visual Studio developer environment and executed all root test programs against the complete implementation archive. Preserved module-only programs and header-only compile tests were not part of those sanitizer runs. The source relocation did not modify production implementations or root sanitizer inputs. The CI workflow also requests GCC, Clang, MSVC, ASan and UBSan jobs. A configured workflow is not evidence that the remote jobs have executed; verify Actions on the final commit.

## Scope limits

No full independent mathematical audit or 100,000-case differential suite has been completed for every numerical API in this continuation. No current-revision ESP32-S3 API-level validation has been run. See [Audit](AUDIT.md) and [Performance](PERFORMANCE.md).
