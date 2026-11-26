#include <phaselis/cpx_phase_unwrap_q.h>

#include <phaselis/mod_phase_unwrap_i32.h>
#include <phaselis/bearing2_q.h>

#include <stddef.h>
#include <limits.h>

bool phaselis_cpx_phase_unwrap_q(phaselis_cpx_q sample,
                           phaselis_cpx_phase_unwrap_state_q *state)
{
    uint32_t phase;
    int64_t next_unwrapped;
    int32_t delta;

    if (state == NULL || state->initialized > 1u ||
        (sample.real == 0 && sample.imag == 0)) return false;
    if (!phaselis_bearing2_q(0, 0, sample.real, sample.imag, &phase))
        return false;

    if (state->initialized == 0u) {
        next_unwrapped = (int64_t)phase;
    } else {
        if (!phaselis_mod_phase_unwrap_i32(state->previous_phase_q0_32,
                                     phase, &delta)) return false;
        if ((delta > 0 && state->unwrapped_phase_q0_32 > INT64_MAX - delta) ||
            (delta < 0 && state->unwrapped_phase_q0_32 < INT64_MIN - delta))
            return false;
        next_unwrapped = state->unwrapped_phase_q0_32 + delta;
    }

    state->previous_phase_q0_32 = phase;
    state->unwrapped_phase_q0_32 = next_unwrapped;
    state->initialized = 1u;
    return true;
}
