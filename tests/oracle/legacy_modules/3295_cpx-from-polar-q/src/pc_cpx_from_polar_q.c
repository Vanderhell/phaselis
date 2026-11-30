#include "pc_cpx_from_polar_q.h"
#include "roundmath/pc_cpx_rotate_q.h"
#include <stddef.h>

bool pc_cpx_from_polar_q(int32_t radius, uint32_t phase_turns_q0_32,
                         pc_cpx_q *result)
{
    const pc_cpx_q vector = {radius, 0};
    pc_cpx_q temporary;
    if (radius < 0 || result == NULL ||
        !pc_cpx_rotate_q(&vector, phase_turns_q0_32, &temporary)) return false;
    *result = temporary;
    return true;
}
