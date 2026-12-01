# Testing and validation

## Run the tests

```sh
cmake -S . -B build -DPHASELIS_BUILD_TESTS=ON -DPHASELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory with `CMAKE_BUILD_TYPE=Release` for optimized
validation. Test targets keep checks active in Release.

## Coverage

- Direct automated calls cover all **31/31** public functions.
- The registered suite includes 89 CTest entries: API tests, independent
  public-header compile checks, C++ inclusion, and the quick-start example.
- The complex rotation and periodic sine-table tests each run 100,000
  deterministic comparisons against a separate long-double reference. The
  complex rotation corpus observed a maximum component error of 64 Q-format
  codes. This is measured test evidence, not a proven global bound.
- Direct call coverage does not establish exhaustive semantic correctness.
  The full independent contract review remains incomplete.

## Recorded host results

| Toolchain | Configuration | Result |
|---|---|---|
| GCC 16.1.0 | Release, strict C99 | 89/89 PASS |
| MSVC 19.42.34444 | Debug, strict warnings | 89/89 PASS |
| MSVC 19.42.34444 | Release, strict warnings | 89/89 PASS |
| GCC 16.1.0 | Debug, strict warnings | 86/86 PASS in the 86-entry suite |
| Clang 22.1.8 | Debug and Release, strict warnings | 86/86 PASS in the 86-entry suite |

Clang AddressSanitizer and UndefinedBehaviorSanitizer each passed 24 root test
programs linked against all 31 production implementation units. These
sanitizer runs did not include every registered CTest target.

Current-source ESP32-S3 API validation: **HW NOT VERIFIED**. See
[Audit](AUDIT.md) and [Performance](PERFORMANCE.md) for limitations and
hardware evidence.
