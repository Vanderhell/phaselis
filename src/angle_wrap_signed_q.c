#include <phaselis/angle_wrap_signed_q.h>

bool phaselis_angle_wrap_signed_q(int32_t angle_q16, int32_t *wrapped_q16)
{
    const int64_t lower = -INT64_C(205887);
    const int64_t period = INT64_C(411775);
    int64_t remainder;

    if (wrapped_q16 == 0) {
        return false;
    }
    remainder = ((int64_t)angle_q16 - lower) % period;
    if (remainder < 0) {
        remainder += period;
    }
    *wrapped_q16 = (int32_t)(remainder + lower);
    return true;
}
