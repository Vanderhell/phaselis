#ifndef RM_CPX_PHASE_UNWRAP_Q_H
#define RM_CPX_PHASE_UNWRAP_Q_H

#include <stdbool.h>
#include <stdint.h>
#include "roundmath/pc_cpx_q.h"

typedef struct {
    int64_t unwrapped_phase_q0_32;
    uint32_t previous_phase_q0_32;
    uint8_t initialized;
} pc_cpx_phase_unwrap_state_q;

/* State must be zero-initialized. A nonzero sample advances continuous phase.
 * Failure (zero vector, antipode, invalid state, or int64 overflow) preserves
 * all state fields. Phase is approximate, in Q0.32 turns. */
bool pc_cpx_phase_unwrap_q(pc_cpx_q sample,
                           pc_cpx_phase_unwrap_state_q *state);

#endif
