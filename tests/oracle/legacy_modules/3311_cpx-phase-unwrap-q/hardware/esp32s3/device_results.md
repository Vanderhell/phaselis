# ESP32-S3 device validation

## Target and firmware

- ESP32-S3 v0.2, 240 MHz, native USB-Serial/JTAG COM36.
- Arduino-ESP32 core 3.3.10; build target `esp32:esp32:esp32s3`.
- Isolated candidate implementation linked with the existing `rm_bearing2_q` and `rm_mod_phase_unwrap_i32` C modules.
- Firmware image: 279,319 bytes flash; 21,436 bytes global RAM. The state object itself is 16 bytes on the host ABI; embedded ABI size is 16 bytes as well.

## Device workload and independent checks

Three deterministic seeded streams (0x33111, 0x33112, 0x33113) each executed 30,007 calls, 90,021 total. Each run included first-sample initialization, zero-vector rejection, invalid initialization marker, positive and negative int64 overflow, exact antipodal ambiguity, followed by 30,000 stateful samples whose phase steps were bounded to ±2^22 Q0.32 codes (strictly below half a turn).

For every accepted sample the host checked state initialization/update rules, exact modular shortest-delta accumulation and CORDIC phase against an independent Python `atan2` reference (32-code guard). Failure cases had to preserve every state field. All three runs passed with zero mismatches. The final accumulator was 1,010,448,276; 3,870,069,554; and 2,136,370,878 codes for the respective seeds.

Mean measured cost was 4,017.10–4,039.78 cycles (about 16.74–16.83 µs at 240 MHz). Maximum observed call cost was 10,701–10,705 cycles (about 44.59–44.60 µs). Timing used `ESP.getCycleCount()` around the candidate call only; USB transfer and host reference work were excluded.

## Result

Device validation supports the host tests for the tested board/core/compiler configuration. No general worst-case bound for the underlying CORDIC phase error is established by this run; the 32-code check is an empirical guard. The caller must still guarantee less than half-turn true phase advance between samples.
