#include <phaselis/angle_add_wrap_q.h>

bool phaselis_angle_add_wrap_q(int32_t a_q16, int32_t b_q16, int32_t *sum_q16)
{
    int64_t sum;
    int64_t remainder;

    if (sum_q16 == 0) {
        return false;
    }
    sum = (int64_t)a_q16 + (int64_t)b_q16;
    remainder = (sum + INT64_C(205887)) % INT64_C(411775);
    if (remainder < 0) {
        remainder += INT64_C(411775);
    }
    *sum_q16 = (int32_t)(remainder - INT64_C(205887));
    return true;
}
