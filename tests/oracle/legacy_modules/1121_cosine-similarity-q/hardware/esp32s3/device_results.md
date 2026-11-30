# ESP32-S3 results: `rm_cosine_similarity3_q15_experiment`

## Device/build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, CPU 240 MHz, USB Serial/JTAG.
- Built the isolated cosine and its isolated Q15 normalization, `q_hypot3`, and `q_div_round_even` dependencies with Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa.
- Harness image 281,019 bytes flash (21% of 1,310,720), global RAM 21,508 bytes (6% of 327,680), including runtime/transport. The implementation's GCC static call-chain estimate remains about 256 bytes and is compiler-specific.

## Oracle validation

Three reset runs each tested 20,000 vector pairs, including same/opposite axes, orthogonal vectors, the `(-4,-4,-4)` clamp regression, invalid zero-vector input and deterministic full-width random triples. Python Decimal at 60-digit precision independently formed the ideal dot divided by product of square roots, then rounded to Q15. All 60,000 calls agreed within 2 raw LSB and remained in [-32768,32768]; invalid calls failed as expected.

| Run | Pairs | Mean cycles/cosine | Max observed |
|---:|---:|---:|---:|
| 1 | 20,000 | 6,402.70 | 86,462 |
| 2 | 20,000 | 6,429.68 | 87,419 |
| 3 | 20,000 | 6,393.71 | 87,425 |
| Total | 60,000 | 6,408.70 | 87,425 |

At 240 MHz the mean is 26.70 microseconds/call. Maximum observations include interrupts and are not WCET guarantees. This is expensive for fast control or sensor-fusion loops on the tested device.

## Host/compiler evidence

GCC structural/property tests passed axis, invalid, symmetry, clamp and 20,000 seeded cases. Host Decimal campaign passed 579,984 pairs with max observed error 2 LSB; this device campaign added 60,000 full-width cases. GCC strict/analyzer, Clang strict source syntax, clang-cl `/W4 /WX`, and Xtensa build passed. ASan/UBSan unavailable because MinGW lacks the runtimes.

## Embedded fit

Potentially useful for infrequent 3D direction comparisons on no-FPU systems when a roughly 256-byte stack chain and ~27 microseconds per comparison are acceptable. It is not a high-rate 3D control primitive on this target. Float or a dedicated DSP/vector unit can be much faster; cosine similarity is not a substitute for angle computation if the actual angle is required.
