#include <phaselis/angle_sub_wrap_q.h>

bool phaselis_angle_sub_wrap_q(int32_t a_q16, int32_t b_q16, int32_t *difference_q16)
{
    int64_t difference;
    int64_t remainder;

    if (difference_q16 == 0) {
        return false;
    }
    difference = (int64_t)a_q16 - (int64_t)b_q16;
    remainder = (difference + INT64_C(205887)) % INT64_C(411775);
    if (remainder < 0) {
        remainder += INT64_C(411775);
    }
    *difference_q16 = (int32_t)(remainder - INT64_C(205887));
    return true;
}
