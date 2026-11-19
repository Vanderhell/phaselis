#include "pc_angle_wrap_unsigned_q.h"
#include "../../1321_rm_angle_wrap_signed_q/implementation/pc_angle_wrap_signed_q.h"

#include <limits.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

static int32_t euclidean_reference(int32_t x)
{
    int64_t r = (int64_t)x % INT64_C(411775);
    if (r < 0) r += INT64_C(411775);
    return (int32_t)r;
}

int main(void)
{
    int32_t out = 17;
    int32_t x;
    uint32_t state = UINT32_C(0xd1b54a35);
    CHECK(!pc_angle_wrap_unsigned_q(0, 0));
    CHECK(out == 17);
    CHECK(pc_angle_wrap_unsigned_q(INT32_MIN, &out));
    CHECK(out == euclidean_reference(INT32_MIN));
    CHECK(pc_angle_wrap_unsigned_q(INT32_MAX, &out));
    CHECK(out == euclidean_reference(INT32_MAX));
    CHECK(pc_angle_wrap_unsigned_q(-411776, &out) && out == 411774);
    CHECK(pc_angle_wrap_unsigned_q(-411775, &out) && out == 0);
    CHECK(pc_angle_wrap_unsigned_q(-1, &out) && out == 411774);
    CHECK(pc_angle_wrap_unsigned_q(0, &out) && out == 0);
    CHECK(pc_angle_wrap_unsigned_q(411774, &out) && out == 411774);
    CHECK(pc_angle_wrap_unsigned_q(411775, &out) && out == 0);

    for (x = -500000; x <= 500000; ++x) {
        int32_t repeated;
        int32_t periodic;
        int32_t signed_value;
        int32_t signed_composition;
        CHECK(pc_angle_wrap_unsigned_q(x, &out));
        CHECK(out == euclidean_reference(x));
        CHECK(out >= 0 && out < 411775);
        CHECK(pc_angle_wrap_unsigned_q(out, &repeated) && repeated == out);
        CHECK(pc_angle_wrap_unsigned_q(x + 411775, &periodic));
        CHECK(periodic == out);
        CHECK(pc_angle_wrap_signed_q(x, &signed_value));
        signed_composition = signed_value < 0 ? signed_value + 411775 : signed_value;
        CHECK(signed_composition == out);
    }
    for (x = 0; x < 100000; ++x) {
        state = state * UINT32_C(1664525) + UINT32_C(1013904223);
        {
            int64_t signed_value = state <= INT32_MAX ? (int64_t)state :
                                   (int64_t)state - INT64_C(4294967296);
            int32_t input = (int32_t)signed_value;
            int32_t signed_result;
            int32_t repeated;
            CHECK(pc_angle_wrap_unsigned_q(input, &out));
            CHECK(out == euclidean_reference(input));
            CHECK(out >= 0 && out < 411775);
            CHECK(pc_angle_wrap_unsigned_q(out, &repeated) && repeated == out);
            CHECK(pc_angle_wrap_signed_q(input, &signed_result));
            CHECK((signed_result < 0 ? signed_result + 411775 : signed_result) == out);
        }
    }
    return 0;
}
