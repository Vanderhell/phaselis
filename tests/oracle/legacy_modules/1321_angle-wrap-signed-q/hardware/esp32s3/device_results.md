# ESP32-S3 validation: `rm_angle_wrap_signed_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; sketch invokes the isolated C implementation.
- Harness footprint: 280,387 bytes flash; 21,508 bytes globals.
- Three repeated serial-triggered board executions, each compared a digest of exact raw outputs with an independent Python Euclidean-modulo oracle.

## Results

| Workload per execution | Calls | Mean cycles/call | Mean time/call | Maximum observed |
|---|---:|---:|---:|---:|
| Exhaustive input interval `[-500000, 500000]` | 1,000,001 | 111.41 | 0.4642 us | 1,397 cycles |
| 22 signed/period boundary vectors + 100,000 seeded full-width `int32_t` inputs | 100,022 | 123.34 | 0.5139 us | 1,361 cycles |

Across three runs, all 3,300,069 outputs matched. Exhaustive means were 111.41, 111.45, and 111.25 cycles; full-width means were 123.34, 123.31, and 123.25 cycles. Hashes remained `0x4C2F4A96` and `0xC71EE51B`. The targeted boundaries included both signed extrema, ±1, the lower/upper interval edges, and period neighbors. Timing includes call and cycle-counter measurement overhead; observed maxima are not WCET guarantees. The operation is stateless.

## Embedded use and cost

Useful when a controller or geometry routine needs signed Q16.16 radians normalized to one shared period, including the full int32 input range. On this 240 MHz ESP32-S3 it takes about 0.46–0.51 us. It is a small setup/control-loop operation; unsigned phase arithmetic is a better representation if the whole system already uses modulo-turn phase. The board harness occupies 280,387 bytes flash, while the actual function has no tables or mutable state; host GCC `-Os` object evidence is documented in `result.md`.

## Verification

GCC strict C11/analyzer property tests, 600,012 C/Python differential inputs, Clang-CL `/W4 /WX`, Arduino/Xtensa build/upload, and all 3,300,069 ESP32-S3 comparisons passed. The Python oracle uses Euclidean modulo and does not reuse the C signed-remainder correction. ASan/UBSan are unavailable in the MinGW toolchain, as recorded in the candidate result.
