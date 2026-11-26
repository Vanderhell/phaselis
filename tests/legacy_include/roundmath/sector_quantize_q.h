#ifndef RM_SECTOR_QUANTIZE_Q_H
#define RM_SECTOR_QUANTIZE_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Nearest of sector_count equal Q0.32 turn sectors; half ties round CCW.
 * The seam code wraps to index zero. Invalid count/output preserves output. */
bool pc_sector_quantize_q(uint32_t phase_turns_q0_32,
                          uint32_t sector_count,
                          uint32_t *sector_index);

#endif
