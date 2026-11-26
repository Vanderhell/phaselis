#ifndef PHASELIS_ANGLE_WRAP_SIGNED_Q_H
#define PHASELIS_ANGLE_WRAP_SIGNED_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Wrap a signed Q16.16 radian code to raw interval [-205887, 205888),
 * using period 411775. Returns false for null output; otherwise writes result. */
bool phaselis_angle_wrap_signed_q(int32_t angle_q16, int32_t *wrapped_q16);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_ANGLE_WRAP_SIGNED_Q_H */
