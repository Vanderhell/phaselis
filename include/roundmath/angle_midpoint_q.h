#ifndef RM_ANGLE_MIDPOINT_Q_H
#define RM_ANGLE_MIDPOINT_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Shortest-arc midpoint of signed Q16.16 radians, floor-rounded by 1 raw LSB. */
bool pc_angle_midpoint_q(int32_t a_q16, int32_t b_q16, int32_t *midpoint_q16);

#endif
