#ifndef RM_TILT_ANGLE_Q_H
#define RM_TILT_ANGLE_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Directed vector angle from +Z in unsigned Q0.32 turns [0, half-turn]. */
bool pc_tilt_angle_q(const int32_t vector_q1_30[3], uint32_t *tilt_turns_q0_32);
#endif
