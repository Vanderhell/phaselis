# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified the image hash.
- Full sketch size: 310,396 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680), including Arduino runtime and harness.

## On-device checks

- PASS 66,560 exhaustive bounded cases: timer rates 0..64, period 1..32, counts/revolution 1..32.
- PASS zero period/count invalidity, null output and output preservation on failure.
- PASS exact nearest-even witnesses 7.5→8 (odd lower integer) and 2.5→2 (even lower integer).
- PASS 1,000,000 seeded full-width uint32 timer/period/CPR cases, including valid zero timer and outputs near/above representable Q16 range. Exact device oracle uses uint64 numerator and denominator and quotient/remainder; host `Fraction` oracle independently cross-checks the rational contract.
- PASS 500,000 constant-memory deterministic conversions repeated twice with matching output hashes.
- Final serial marker: `RMDEVICE|PASS|checks=1066560|million_random=1000000|stable_replay=500000`.

## Speed

- Practical 80 MHz timer scenario, period jitter around 48,000 ticks and 1,024 counts/revolution: average 268.74 cycles/call; batch averages 268.73..268.74.
- Ten 100,000-call batches at 240 MHz. Includes pseudo-random period generation, 64-bit divide/remainder, loop and sink. Approximately 1.12 microseconds/call in the test harness. Whether this meets an encoder ISR budget depends on target event rate and interrupt design.

## Use and category

Category: encoder speed estimation / fixed-point conversion. Useful when period between encoder events and configured x1/x2/x4 effective counts/revolution are available, and the application needs deterministic Q16 RPM. It has no direction or position state; combine with quadrature decoding when needed. At very low speed, period-based measurement is useful; at high event rates, count-per-window may be cheaper. Ensure timer wrap and timeout/no-pulse policy are handled by the caller.
