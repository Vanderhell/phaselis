#ifndef PHASELIS_CPX_PHASE_UNWRAP_Q_H
#define PHASELIS_CPX_PHASE_UNWRAP_Q_H
#include <stdbool.h>
#include <stdint.h>
#include <phaselis/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif



typedef struct {
    int64_t unwrapped_phase_q0_32;
    uint32_t previous_phase_q0_32;
    uint8_t initialized;
} phaselis_cpx_phase_unwrap_state_q;

/* State must be zero-initialized. A nonzero sample advances continuous phase.
 * Failure (zero vector, antipode, invalid state, or int64 overflow) preserves
 * all state fields. Phase is approximate, in Q0.32 turns. */
bool phaselis_cpx_phase_unwrap_q(phaselis_cpx_q sample,
                           phaselis_cpx_phase_unwrap_state_q *state);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_CPX_PHASE_UNWRAP_Q_H */
