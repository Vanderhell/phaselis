#include <phaselis/angle_wrap_signed_q.h>

#include <limits.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

static int32_t reference(int32_t x)
{
    int64_t y = (int64_t)x + INT64_C(205887);
    int64_t r = y % INT64_C(411775);
    if (r < 0) r += INT64_C(411775);
    return (int32_t)(r - INT64_C(205887));
}

int main(void)
{
    int32_t out = 17;
    int32_t x;
    uint32_t state = UINT32_C(0x91e10da5);
    CHECK(!phaselis_angle_wrap_signed_q(0, 0));
    CHECK(out == 17);
    CHECK(phaselis_angle_wrap_signed_q(INT32_MIN, &out));
    CHECK(out == reference(INT32_MIN));
    CHECK(phaselis_angle_wrap_signed_q(INT32_MAX, &out));
    CHECK(out == reference(INT32_MAX));
    CHECK(phaselis_angle_wrap_signed_q(-205888, &out) && out == 205887);
    CHECK(phaselis_angle_wrap_signed_q(-205887, &out) && out == -205887);
    CHECK(phaselis_angle_wrap_signed_q(205887, &out) && out == 205887);
    CHECK(phaselis_angle_wrap_signed_q(205888, &out) && out == -205887);
    CHECK(phaselis_angle_wrap_signed_q(0, &out) && out == 0);

    for (x = -500000; x <= 500000; ++x) {
        int32_t y;
        int32_t periodic;
        CHECK(phaselis_angle_wrap_signed_q(x, &out));
        CHECK(out == reference(x));
        CHECK(out >= -205887 && out <= 205887);
        CHECK(phaselis_angle_wrap_signed_q(out, &y) && y == out);
        CHECK(phaselis_angle_wrap_signed_q(x + 411775, &periodic));
        CHECK(periodic == out);
    }
    for (x = 0; x < 100000; ++x) {
        state = state * UINT32_C(1664525) + UINT32_C(1013904223);
        {
            int64_t signed_value = state <= INT32_MAX ? (int64_t)state :
                                   (int64_t)state - INT64_C(4294967296);
            int32_t input = (int32_t)signed_value;
            int32_t repeated;
            CHECK(phaselis_angle_wrap_signed_q(input, &out));
            CHECK(out == reference(input));
            CHECK(out >= -205887 && out <= 205887);
            CHECK(phaselis_angle_wrap_signed_q(out, &repeated) && repeated == out);
        }
    }
    return 0;
}
