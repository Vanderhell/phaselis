# ESP32-S3 device result: `rm_tick_to_phase_q`

## Device and build

- ESP32-S3 revision v0.2, CPU 240 MHz; USB serial/JTAG on COM36.
- Arduino-ESP32 3.3.10 / Xtensa GCC 14.2.0; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Sketch image: 310,464 bytes (23% of 1,310,720-byte app partition); global data 22,192 bytes (6% of 327,680-byte SRAM). Includes test harness and Arduino runtime, not isolated production cost.

## On-device validation

Serial result: `RMDEVICE|rm_tick_to_phase_q|PASS|known=9|exhaustive=2096128|random=500000|invalid=250427|checksum=3619873450|cycles_x100=23599|min_x100=23591|max_x100=23604|cpu_mhz=240|sink=3403238853`.

- Exhaustively tested all 2,096,128 valid `(tick, period)` pairs for periods 1 through 2,047. Each result mapped back to the same tick through candidate 169; decrementing the result mapped to the preceding tick, proving the returned phase is the smallest phase in the bucket.
- 500,000 seeded full-width pairs tested. 250,427 invalid pairs were rejected, preserving the output sentinel. Valid results satisfied round-trip and minimality.
- Fixed vectors include period 3 rounding counterexample, period 8, maximum uint32 period/final tick, zero period, equal/out-of-range tick, and null output.

## Timing and embedded assessment

Five batches of 10,000 variable-tick conversions with period 997 measured 23,599 cycles/call (min 23,591, max 23,604), about 98.3 microseconds at 240 MHz. This includes call and loop overhead. The cost is dominated by 64-bit division/remainder on this target, so the primitive fits setup/calibration or infrequent phase conversion better than a tight control loop on a small MCU. A precomputed table may be faster for a fixed small period at ROM cost.

## Harness

`esp32s3.ino` links isolated copies of candidates 169 and 170; candidate 169 checks inverse mapping. Deterministic PRNG seed: `0x524D0170`.