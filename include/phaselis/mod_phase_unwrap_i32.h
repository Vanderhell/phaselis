#ifndef PHASELIS_MOD_PHASE_UNWRAP_I32_H
#define PHASELIS_MOD_PHASE_UNWRAP_I32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return the unique shortest signed delta from previous to current modulo
 * 2^32. The antipodal difference is ambiguous and returns false. */
bool phaselis_mod_phase_unwrap_i32(uint32_t previous, uint32_t current,
                                   int32_t *delta);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_MOD_PHASE_UNWRAP_I32_H */
