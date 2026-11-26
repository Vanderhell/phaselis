#ifndef PHASELIS_AXIS_ANGLE_SMALL_Q_H
#define PHASELIS_AXIS_ANGLE_SMALL_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* First-order small axis-angle delta (signed Q16.16 rad, |angle|<=655 codes)
 * to normalized scalar-first Q1.30 quaternion. Axis must have Q1.30 magnitude
 * within 2 codes of one. */
bool phaselis_axis_angle_small_q(const int32_t axis_q1_30[3],int32_t angle_rad_q16_16,
                           int32_t quaternion_q1_30[4]);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_AXIS_ANGLE_SMALL_Q_H */
