#ifndef PHASELIS_ANGLE_SUB_WRAP_Q_H
#define PHASELIS_ANGLE_SUB_WRAP_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Subtract signed Q16.16 radian codes and wrap to [-205887, 205888).
 * Widens before subtraction; output may alias either input object. */
bool phaselis_angle_sub_wrap_q(int32_t a_q16, int32_t b_q16, int32_t *difference_q16);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_ANGLE_SUB_WRAP_Q_H */
