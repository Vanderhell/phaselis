#ifndef PHASELIS_ANGLE_ADD_WRAP_Q_H
#define PHASELIS_ANGLE_ADD_WRAP_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Add signed Q16.16 radian codes and wrap to [-205887, 205888).
 * Widens both operands before addition; output may alias either input object. */
bool phaselis_angle_add_wrap_q(int32_t a_q16, int32_t b_q16, int32_t *sum_q16);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_ANGLE_ADD_WRAP_Q_H */
