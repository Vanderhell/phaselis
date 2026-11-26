#ifndef RM_STEPPER_STEPS_FROM_ANGLE_I32_H
#define RM_STEPPER_STEPS_FROM_ANGLE_I32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_stepper_steps_from_angle_i32(int32_t angle_q16_16_degrees,uint32_t steps_per_revolution,int32_t *steps);
#endif
