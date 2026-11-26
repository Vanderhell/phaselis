#ifndef RM_ANGLE_WRAP_SIGNED_Q_H
#define RM_ANGLE_WRAP_SIGNED_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Wrap a signed Q16.16 radian code to raw interval [-205887, 205888),
 * using period 411775. Returns false for null output; otherwise writes result. */
bool pc_angle_wrap_signed_q(int32_t angle_q16, int32_t *wrapped_q16);

#endif
