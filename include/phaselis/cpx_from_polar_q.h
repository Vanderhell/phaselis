#ifndef PHASELIS_CPX_FROM_POLAR_Q_H
#define PHASELIS_CPX_FROM_POLAR_Q_H
#include <stdbool.h>
#include <phaselis/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


bool phaselis_cpx_from_polar_q(int32_t radius, uint32_t phase_turns_q0_32,
                         phaselis_cpx_q *result);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_CPX_FROM_POLAR_Q_H */
