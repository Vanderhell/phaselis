#ifndef PHASELIS_ANGLE_MIDPOINT_Q_H
#define PHASELIS_ANGLE_MIDPOINT_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Shortest-arc midpoint of signed Q16.16 radians, floor-rounded by 1 raw LSB. */
bool phaselis_angle_midpoint_q(int32_t a_q16, int32_t b_q16, int32_t *midpoint_q16);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_ANGLE_MIDPOINT_Q_H */
