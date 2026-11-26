#include <phaselis/cpx_from_polar_q.h>
#include <phaselis/cpx_rotate_q.h>
#include <stddef.h>

bool phaselis_cpx_from_polar_q(int32_t radius, uint32_t phase_turns_q0_32,
                         phaselis_cpx_q *result)
{
    const phaselis_cpx_q vector = {radius, 0};
    phaselis_cpx_q temporary;
    if (radius < 0 || result == NULL ||
        !phaselis_cpx_rotate_q(&vector, phase_turns_q0_32, &temporary)) return false;
    *result = temporary;
    return true;
}
