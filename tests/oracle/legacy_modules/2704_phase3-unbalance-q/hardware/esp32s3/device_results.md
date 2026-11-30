# ESP32-S3 device results: `rm_phase3_unbalance_q_experiment`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated implementation is checked against a Python arbitrary-precision oracle computing `D=max(|3p_i-S|)`, then exact nearest-even rounding of `(D << 16) / S`. All-zero input and null output are invalid; failures preserve the sentinel.
- Each run exhausts all 9,261 triples in `[0,20]^3`, tests 686 directed uint32 edge/null-output tuples, and checks 50,000 seeded full-width triples.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 59,947 | 0 | 0.95648 µs | 4,544 |
| 2 | 59,947 | 0 | 0.94717 µs | 4,486 |
| 3 | 59,947 | 0 | 0.94515 µs | 4,490 |
| Total | 179,841 | 0 | — | — |

All Q16.16 values, zero-sum rejection, and failure sentinels matched. Maximum observed cycles are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,711 bytes flash and 21,436 bytes global RAM, including runtime/USB serial support. Candidate host `-Os` reports 128 bytes text and 8 bytes stack; harness is not candidate-only cost.

## Purpose and category

Category: three-phase motor, inverter and grid magnitude diagnostics. Computes maximum phase deviation from the three-phase average divided by that average, as a dimensionless nearest-even Q16.16 fraction.

## Limitations

Inputs must be same-scale nonnegative RMS or other selected phase magnitudes. Output is a ratio, not percent; multiply by 100 only in a separately checked presentation layer. This is not IEC sequence-component voltage unbalance and does not acquire/calibrate phase signals or set trip thresholds. Device samples full-width triples but does not exhaust uint32³; timing is not WCET.
