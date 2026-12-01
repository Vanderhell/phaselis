# Audit summary

## Public interface

- 31 callable C99 functions and one public complex-value type.
- Direct automated calls cover 31/31 functions.
- Public declarations are checked against production definitions.
- Current ESP32-S3 API validation: **HW NOT VERIFIED**.

Direct call coverage confirms that each entry point is exercised; it does not
prove correctness for every input. Broad independent contract review remains
incomplete.

## Confirmed integration issues

1. Three complex-value headers and the phase-unwrapping dependency were not
   self-contained for installed use. Their includes and declarations were
   corrected.
2. Two generated headers contained self-referential macros, malformed guards,
   and misplaced C++ linkage blocks. They were replaced with standalone public
   declarations.
3. CMake used generic options and source globbing and did not provide an
   installable namespaced package. It now uses explicit sources, library-scoped
   options, `Phaselis::Phaselis`, and install/export rules.
4. Test linkage did not resolve test-only historical symbol names. The
   applicable test targets now link against the public library symbols.

No production mathematics were changed. No reproduced numerical algorithm
defect is recorded.

## Validation evidence

- MSVC 19.42.34444, strict Debug and Release: 89/89 CTest entries passed in
  each configuration.
- GCC 16.1, strict C99 Release: 89/89 CTest entries passed.
- GCC 16.1 and Clang 22.1.8 Debug/Release previously passed 86/86 entries;
  those exact configurations have not been rerun with the 89-entry suite.
- Clang AddressSanitizer and UndefinedBehaviorSanitizer passed 24 root test
  programs. Other CTest programs were not part of that sanitizer run.
- Installed C and C++ `find_package(Phaselis)` consumers, direct-source example
  integration, and whole-archive linking passed in the recorded checks.
- Full per-API mathematical review and broad differential tests remain
  incomplete. Current ESP32-S3 validation is **HW NOT VERIFIED**.
