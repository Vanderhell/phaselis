#ifndef RM_MOD_PHASE_UNWRAP_I32_H
#define RM_MOD_PHASE_UNWRAP_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Return the shortest signed delta from previous to current modulo 2^32. */
bool pc_mod_phase_unwrap_i32(uint32_t previous, uint32_t current,
                             int32_t *delta);
#endif
