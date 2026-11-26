#ifndef RM_ANGLE_WRAP_UNSIGNED_Q_H
#define RM_ANGLE_WRAP_UNSIGNED_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Wrap signed Q16.16 radians to nonnegative raw interval [0, 411775). */
bool pc_angle_wrap_unsigned_q(int32_t angle_q16, int32_t *wrapped_q16);

#endif
