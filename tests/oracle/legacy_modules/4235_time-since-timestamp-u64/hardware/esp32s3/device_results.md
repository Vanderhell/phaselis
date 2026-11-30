# ESP32-S3 device validation: `rm_time_since_timestamp_u64`

## Device and build

- ESP32-S3 v0.2 over USB Serial/JTAG, 240 MHz, Arduino ESP32 core 3.3.10.
- Tested production implementation; firmware image 278,551 bytes and global RAM 21,436 bytes.

## Tests and measurements

Three runs each checked 100,012 `(now, timestamp, output-is-null)` tuples (300,036 total). Directed inputs included equal timestamps, future timestamp rejection, zero/`UINT64_MAX` endpoints, and the maximum representable age; each run also included 100,000 deterministic full-width pairs. Python arbitrary-precision subtraction independently checked nonnegative age and failure-sentinel preservation. All results matched.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 100,012 | 0 | 28.20 | 3,907 |
| 2 | 100,012 | 0 | 28.54 | 3,874 |
| 3 | 100,012 | 0 | 29.38 | 4,413 |

Mean cost was 0.118–0.122 microseconds at 240 MHz. Maximums are observed samples, not WCET bounds.

## Use and category

Category: timestamp age / monotonic timer arithmetic. Computes `now - timestamp` only when the timestamp is not in the future. Useful for elapsed-time checks on extended counters sharing one unit and epoch. It is not a modular wraparound helper.
