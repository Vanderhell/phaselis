#ifndef PHASELIS_SECTOR_QUANTIZE_Q_H
#define PHASELIS_SECTOR_QUANTIZE_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Nearest of sector_count equal Q0.32 turn sectors; half ties round CCW.
 * The seam code wraps to index zero. Invalid count/output preserves output. */
bool phaselis_sector_quantize_q(uint32_t phase_turns_q0_32,
                          uint32_t sector_count,
                          uint32_t *sector_index);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_SECTOR_QUANTIZE_Q_H */
