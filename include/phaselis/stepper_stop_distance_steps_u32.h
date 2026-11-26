#ifndef PHASELIS_STEPPER_STOP_DISTANCE_STEPS_U32_H
#define PHASELIS_STEPPER_STOP_DISTANCE_STEPS_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Conservative whole-step stopping distance for Q16.16 steps/s and
 * positive Q16.16 steps/s^2. Zero speed returns zero. Nonzero speed with
 * nonpositive deceleration, null output, or a result above UINT32_MAX fails
 * without changing the output. */
bool phaselis_stepper_stop_distance_steps_u32(int32_t velocity_q16_16_steps_per_s,
    int32_t deceleration_q16_16_steps_per_s2, uint32_t *steps);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_STEPPER_STOP_DISTANCE_STEPS_U32_H */
