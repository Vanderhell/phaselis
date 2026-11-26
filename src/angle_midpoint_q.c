#include <phaselis/angle_midpoint_q.h>

static int32_t wrap_signed(int64_t angle)
{
    int64_t remainder = (angle + INT64_C(205887)) % INT64_C(411775);
    if (remainder < 0) {
        remainder += INT64_C(411775);
    }
    return (int32_t)(remainder - INT64_C(205887));
}

static int32_t floor_half(int32_t value)
{
    int32_t result = value / 2;
    if (value < 0 && value % 2 != 0) {
        --result;
    }
    return result;
}

bool phaselis_angle_midpoint_q(int32_t a_q16, int32_t b_q16, int32_t *midpoint_q16)
{
    int32_t delta;
    int32_t half_delta;

    if (midpoint_q16 == 0) {
        return false;
    }
    delta = wrap_signed((int64_t)b_q16 - (int64_t)a_q16);
    half_delta = floor_half(delta);
    *midpoint_q16 = wrap_signed((int64_t)a_q16 + half_delta);
    return true;
}
