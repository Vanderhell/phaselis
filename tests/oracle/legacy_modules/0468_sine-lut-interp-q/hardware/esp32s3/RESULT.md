# ESP32-S3 validation: `rm_sine_lut_interp_q`

## Result and category

PASS on RoundMath ESP32-S3 dongle v0.2, 240 MHz, COM36 (USB-Serial/JTAG). Category: DSP / periodic waveform table lookup. The function interpolates between uniformly spaced signed samples using a Q0.32 phase, wraps the last sample to the first, and rounds the final weighted result to nearest-even. Device marker:

```text
RMDEVICE|DONE|checks=107028|exhaustive=7020|explicit=4|invalid=4|random_fullrange=100000|monotonic_steps=2048|oracle_rows=256
```

All 256 full-range table records emitted by the target matched the Python arbitrary-precision oracle.

## Coverage

- 7,020 exhaustive cases: every table of lengths 1..4 over values [-2,2], at nine phase boundaries.
- Four explicit cases covering INT32_MIN/INT32_MAX endpoints, half phase, quarter phase and UINT32_MAX phase for a one-entry table.
- Four invalid-argument cases for null table/count zero, zero count, null table/nonzero count, and null output; writable outputs remain unchanged on failure.
- 100,000 deterministic random tables of lengths 1..64 with full-range int32 samples and full-range uint32 phases, checked on-device against an independently coded int64 weighted-sum/nearest-even reference.
- 2,048 increasing phase steps over a monotone two-sample table, checking output monotonicity.
- 256 deterministic full-range table/phase vectors (1..64 samples) streamed as fixed-width hex and checked by Python arbitrary-precision rational arithmetic.
- Production regression compiled with GCC C11 `-O2 -Wall -Wextra -Werror` and passed. Candidate Python suite: 3 passed.

## Runtime comparison and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. The exact candidate source was copied from `implementation/`, uploaded to COM36 and verified by esptool. Full test image: 311,508 bytes flash and 22,960 bytes global/static RAM, including test table and hex buffer.

On the same 64-sample table and identical phase sequence, five runs of 100,000 calls averaged 111.61 cycles/call for interpolation (0.465 us) and 38.19 cycles/call for nearest-neighbor lookup (0.159 us), a 2.92x ratio at 240 MHz. Both timed loops include phase generation and checksum work. This quantifies the smoothing cost against that specific baseline; it is not isolated function latency.

## Reproduction

Compile and upload with the FQBN above. The sketch prints `READY|SLI` and waits for a host byte before testing. Then run:

```powershell
python research/batch_0001_1000/0468_rm_sine_lut_interp_q/embedded/esp32s3/verify_device.py
```

The verifier sends the start byte, compares every `SLI` record with the independent Python oracle, and requires at least 256 rows and the firmware `DONE` marker. Seed: `0x4681A123`.
