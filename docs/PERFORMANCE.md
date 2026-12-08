# Performance and memory

## ESP32-S3 validation firmware

The validation firmware was built with ESP-IDF v5.5.1, Xtensa GCC 14.2.0 and `-O3`, for an ESP32-S3 revision v0.2 at 240 MHz. Its complete app image was 212,336 bytes (0x33d70), including ESP-IDF runtime, test harness and linked Phaselis modules. This is not an isolated library flash measurement.

Per-API cycles, isolated library flash contribution, static RAM contribution and measured stack high-water usage were not collected. The runner was configured with a 16,384-byte main task stack and completed without stack overflow; this is not a measured stack-usage bound.
