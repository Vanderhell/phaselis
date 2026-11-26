#ifndef PHASELIS_TILT_ANGLE_Q_H
#define PHASELIS_TILT_ANGLE_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Directed vector angle from +Z in unsigned Q0.32 turns [0, half-turn]. */
bool phaselis_tilt_angle_q(const int32_t vector_q1_30[3], uint32_t *tilt_turns_q0_32);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_TILT_ANGLE_Q_H */
