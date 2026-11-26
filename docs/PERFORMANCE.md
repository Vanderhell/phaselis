# Performance and memory

## Current revision

- Per-API cycle counts and execution-time distributions: **NOT MEASURED**.
- Isolated library flash contribution: **NOT MEASURED**.
- Isolated static RAM contribution: **NOT MEASURED**.
- Per-function stack usage: **NOT MEASURED**.
- Current revision ESP32-S3 validation: **HW NOT VERIFIED**.

No per-operation timing or library-only footprint claim is made. The implementations use bounded loops and caller-owned values/buffers; exact worst-case timing and stack bounds have not been measured or proven for each API.

## Historical project-level firmware record

A prior project test firmware report recorded a 13-program project marker on an ESP32-S3, a whole test firmware size of 329,984 bytes, and 22,184 bytes of static RAM for the `WHOLE_SKETCH` scope. These are historical whole-test-firmware/runtime figures, not isolated Phaselis library measurements, and they do not establish current-revision API-level hardware coverage or per-API performance.
