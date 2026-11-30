#ifndef RM_CPX_FROM_POLAR_Q_H
#define RM_CPX_FROM_POLAR_Q_H
#include <stdbool.h>
#include "roundmath/pc_cpx_q.h"

bool pc_cpx_from_polar_q(int32_t radius, uint32_t phase_turns_q0_32,
                         pc_cpx_q *result);

#endif
