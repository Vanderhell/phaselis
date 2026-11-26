#include <phaselis/angle_wrap_unsigned_q.h>

bool phaselis_angle_wrap_unsigned_q(int32_t angle_q16, int32_t *wrapped_q16)
{
    int32_t remainder;

    if (wrapped_q16 == 0) {
        return false;
    }
    remainder = angle_q16 % INT32_C(411775);
    if (remainder < 0) {
        remainder += INT32_C(411775);
    }
    *wrapped_q16 = remainder;
    return true;
}
