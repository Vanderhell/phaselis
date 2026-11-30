# ESP32-S3 device results

- Primitive: `rm_dds_index_to_phase_u32` (SPECIALIZED), map an equal-width table index to the start phase of its Q0.32 bin using floor division.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,515 bytes flash and 21,436 bytes globals.
- Three runs each checked 31,155 index/count pairs (93,465 total) against Python exact integer floor `(index << 32) // count`. All outputs and failure sentinels matched; each run rejected 15,003 zero-count or index>=count inputs.
- Corpus included count=1, power-of-two and irregular counts, 360/1024 and uint32-scale bins, first/middle/last indices, 256 small exhaustive count grids, uint32 endpoints, and 30,000 seeded full-width pairs per run.
- Mean latency was 0.3864, 0.3768, and 0.3880 us; maximum observed 5,780, 6,760, and 6,767 cycles (interrupt/scheduling outliers). Runtime uses one 64-bit division.
- Arduino/Xtensa compile/upload passed. Existing host research contains the arbitrary-precision oracle and boundary validation.
- Useful for low-rate DDS table/bin setup when bins need equal phase spacing and a clear floor rule. It is not itself a waveform lookup/interpolator; for a fixed power-of-two table, a shift may be cheaper.
