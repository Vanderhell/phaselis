#ifndef PHASELIS_CPX_ROTATE_Q_H
#define PHASELIS_CPX_ROTATE_Q_H
#include <stdbool.h>
#include <phaselis/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Rotate same-scale int32 components CCW by unsigned Q0.32 turns. */
bool phaselis_cpx_rotate_q(const phaselis_cpx_q *input, uint32_t angle_turns_q0_32,
                     phaselis_cpx_q *output);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_CPX_ROTATE_Q_H */
