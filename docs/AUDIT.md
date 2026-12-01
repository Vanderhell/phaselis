# Audit register

## Scope

- Current callable public API inventory: **31** functions in `include/phaselis/`.
- Public non-callable value type: `phaselis_cpx_q`.
- Direct enabled test calls located: **31/31**.
- Current revision ESP32-S3 coverage: **HW NOT VERIFIED**.
- Historical module packages and test sources are preserved under `tests/oracle/legacy_modules/`; they are not production modules.

The count is based on public declarations, checked against production definitions in `src/`; it does not use catalog package counts as an API count. Direct-call coverage is syntactic and enabled-test evidence, not proof of exhaustive semantic correctness. A normalized comparison against the prior committed source revision found implementation bodies unchanged for all 31 migrated callable APIs.

## Confirmed migration defects and corrections

1. Repaired three complex-value public headers and the phase-unwrapping dependency to use self-contained installed namespaced headers.
2. The generated `q_div_round_even.h` and `mod_phase_unwrap_i32.h` contained self-referential macros, invalid trailing guards and misplaced C++ linkage closes. Replaced both facades with self-contained headers and balanced `extern "C"` blocks.
3. CMake used generic option names, production source globbing and lacked an installable namespaced package. It now has an explicit source list, `Phaselis::Phaselis`, library-specific options, install/export package files and optional tests.
4. Previous CTest archive wiring did not provide compatibility symbol mappings after namespacing. The current configuration builds preserved module tests against the namespaced library and keeps them enabled.

No mathematical production algorithm change was made in this continuation. No reproduced production arithmetic defect is recorded.

## Validation status

- GCC 16.1.0 strict C99 Debug/Release: PASS, 86/86 CTest entries in each configuration.
- Clang 22.1.8 Windows GNU target strict C99 Debug/Release: PASS, 86/86 each.
- MSVC 19.42.34444 strict Debug/Release: PASS, 86/86 each.
- Clang AddressSanitizer and UndefinedBehaviorSanitizer: PASS on all 24 root test programs, each linked against the full 31-unit library. Archived module tests were not included in the instrumented run.
- Installed C and C++ `find_package(Phaselis)` consumers: PASS. Direct source integration for the quick-start module: PASS. Whole-archive link: PASS; 31 namespaced public symbols found.
- GitHub Actions on the final commit: pending.
- Post-relocation GCC, Clang (Windows GNU target), and MSVC Debug/Release each execute 86/86 tests successfully.
- Full independent per-API contract review and broad differential suites: incomplete.

## Product API naming migration

The cosine-similarity, three-phase unbalance, and 3D vector-normalization APIs use product names without research-state suffixes. CMake archived-test symbol mappings and direct tests were updated to call the renamed symbols. Production arithmetic bodies were not altered.

- Current naming revision: MSVC 19.42.34444.0 strict Debug and Release, **89/89 CTest PASS** in each configuration, with archived oracle tests enabled.
