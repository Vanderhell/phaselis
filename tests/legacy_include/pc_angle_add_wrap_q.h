#ifndef RM_ANGLE_ADD_WRAP_Q_H
#define RM_ANGLE_ADD_WRAP_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Add signed Q16.16 radian codes and wrap to [-205887, 205888).
 * Widens both operands before addition; output may alias either input object. */
bool pc_angle_add_wrap_q(int32_t a_q16, int32_t b_q16, int32_t *sum_q16);

#endif
