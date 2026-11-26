# Contributing

Contributions should preserve the documented C99 contracts and avoid unrelated features or algorithm substitutions.

## Local checks

```sh
cmake -S . -B build -DPHASELIS_BUILD_TESTS=ON -DPHASELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

For changes to arithmetic or approximations, include independently derived expected values, boundary cases, invalid-input behavior, and failure-output checks. Keep checks active in Release and state the compiler/configuration actually run. Do not claim hardware or performance validation unless it was executed and recorded.
