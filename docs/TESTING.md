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
- Root test programs: 26, including `tests/direct_api_edges.c`, the sine-table differential test, and the complex-rotation differential test.
- Preserved module test programs registered by CTest: 29; one archived test for an operation owned outside this API surface is not registered.
- Public-header checks: 32 independent C translation units and one combined C++ translation unit.
- Total CTest entries: prior records list 86; the current full suite has 89.

Direct-call presence establishes that each API is invoked by an automated test. It does not by itself establish full semantic or numerical coverage. `direct_api_edges.c` adds independent expected-value checks and failure-preservation cases for the 13 APIs previously lacking a located direct test.

The original module packages and validation sources are preserved under `tests/oracle/legacy_modules/`. CMake registers their applicable test programs from that location; these files remain outside the production modules.

### Current continuation validation: periodic sine-table interpolation

`tests/phaselis_sine_lut_interp_q_differential.c` adds 100,000 fixed-seed cases against a separate long-double interpolation oracle, plus phase wrap, signed extrema, nearest-even positive/negative ties, NULL/zero-count errors, and unchanged-output checks. In the current GCC 16.1 strict C99 Release configuration, the full registered suite passed **88/88** (29.23 s). This test observed exact agreement on its cases; that is corpus evidence, not a proven global error bound. Current-revision Debug, Clang, MSVC, sanitizers, remote CI, and ESP32-S3 have not been rerun for this addition.

The pushed commit `0a57594ca24859894f668a39be3bc8d6d83fd194` triggered [GitHub Actions run 46444708178](https://github.com/Vanderhell/phaselis/actions/runs/46444708178). All eight jobs failed before starting any steps (zero steps), so remote CI is blocked and did not execute tests.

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

### Current continuation validation: complex rotation

`tests/cpx_rotate_q_differential.c` directly checks the Phaselis CORDIC rotation with 100,000 fixed-seed full-int32 complex vectors, signed-boundary combinations, nine phase landmarks, in-place aliasing, NULL inputs, and output preservation on failure. The independent long-double sine/cosine oracle observed at most 64 component codes of error; that threshold is measured on this corpus, not a proven global bound. The test is enabled in CMake/CTest and links libm only for the test executable on Unix. GCC 16.1 strict C99 Release passed the full current suite, 89/89 CTest entries (30.32 s).

## Product API naming migration

Three previously validated vector/phase APIs had research-state suffixes removed from public symbols, headers and implementation filenames. Their production function bodies were preserved. Current revision is being revalidated after this source-level rename; earlier host and hardware evidence applies to the validated algorithms and is recorded separately above.

### Current product API rename validation

After renaming the cosine-similarity, phase-unbalance and 3D vector-normalization APIs, MSVC 19.42.34444.0, Visual Studio 2022 x64, strict warnings passed **89/89 CTest in Debug** and **89/89 CTest in Release**. Preserved module tests remain enabled and mapped to the product symbols. This is host validation of the current naming/source revision; it is not a new hardware run.
