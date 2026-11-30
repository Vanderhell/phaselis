# ESP32-S3 device results: `rm_cpx_from_polar_q`

## Target and method

- ESP32-S3 revision v0.2 at 240 MHz, Arduino-ESP32 core 3.3.10, USB-Serial/JTAG COM36.
- Candidate wrapper and its isolated `rm_cpx_rotate_q` dependency were compiled as separate C translation units. The direct rotation call was also used as a device-side composition comparator.
- Cycle counter encloses only `rm_cpx_from_polar_q`; reference call and serial traffic are excluded.
- Python integer CORDIC oracle matched the exact discrete implementation; an independent host trigonometric check measured ideal component error.
- Test firmware image: 279,371 B flash program storage; 21,436 B global RAM.

## Workload and results

Three seeded runs (`0x32951`–`0x32953`), 165,587 cases each (496,761 total), all exact candidate/reference matches with zero bound violations:

- Radius sweep 0..65,535 with a deterministic full-range phase sequence.
- Directed radii `-1, 0, 1, 32767, 32768, 46341, INT32_MAX` across seven cardinal, diagonal, and wrap-end phases.
- Null output, negative radius rejection, and output-preservation behavior.
- 100,000 seeded full-width signed radii and uint32 phases per run.
- Maximum observed ideal component errors by run: 37, 34, and 32 raw codes, all below the inherited 200-code bound.

Mean candidate times were 11.943965, 11.913884, and 11.900671 us at 240 MHz. Maximum observed call was 11,304 cycles (47.10 us), not a formal worst-case bound.

## Interpretation

Hardware confirms this is exactly the `(radius,0)` full-width rotation composition, with the wrapper's additional nonnegative-radius/null-output checks. It is useful for polar-to-Cartesian workflows whose radius can exceed the production int16 rotation domain, but adds no faster numerical path; the status remains SPECIALIZED and isolated.
