#ifndef PHASELIS_STEPPER_STEPS_FROM_ANGLE_I32_H
#define PHASELIS_STEPPER_STEPS_FROM_ANGLE_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool phaselis_stepper_steps_from_angle_i32(int32_t angle_q16_16_degrees,uint32_t steps_per_revolution,int32_t *steps);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_STEPPER_STEPS_FROM_ANGLE_I32_H */
