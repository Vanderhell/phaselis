#include "pc_angle_midpoint_q.h"
#include "../../1321_rm_angle_wrap_signed_q/implementation/pc_angle_wrap_signed_q.h"
#include "../../1323_rm_angle_add_wrap_q/implementation/pc_angle_add_wrap_q.h"
#include "../../1324_rm_angle_sub_wrap_q/implementation/pc_angle_sub_wrap_q.h"

#include <limits.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

static int32_t wrap_reference(int64_t value)
{
    int64_t r = (value + INT64_C(205887)) % INT64_C(411775);
    if (r < 0) r += INT64_C(411775);
    return (int32_t)(r - INT64_C(205887));
}

static int32_t reference(int32_t a, int32_t b)
{
    int32_t delta = wrap_reference((int64_t)b - a);
    int32_t half = delta / 2;
    if (delta < 0 && delta % 2 != 0) --half;
    return wrap_reference((int64_t)a + half);
}

static int32_t compose(int32_t a, int32_t b)
{
    int32_t delta, result;
    if (!pc_angle_sub_wrap_q(b, a, &delta)) return INT32_MIN;
    delta = delta / 2 - ((delta < 0 && delta % 2 != 0) ? 1 : 0);
    if (!pc_angle_add_wrap_q(a, delta, &result)) return INT32_MIN;
    return result;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -411776,
        -411775, -205888, -205887, -194449, -102944, -1, 0, 1,
        102944, 194449, 205887, 205888, 411774, 411775,
        INT32_MAX - 1, INT32_MAX};
    int32_t out = 17;
    uint32_t state = UINT32_C(0x243f6a88);
    CHECK(!pc_angle_midpoint_q(0, 1, 0));
    CHECK(out == 17);
    for (unsigned i = 0; i < sizeof edge / sizeof edge[0]; ++i) {
        for (unsigned j = 0; j < sizeof edge / sizeof edge[0]; ++j) {
            CHECK(pc_angle_midpoint_q(edge[i], edge[j], &out));
            CHECK(out == reference(edge[i], edge[j]));
            CHECK(out == compose(edge[i], edge[j]));
            CHECK(out >= -205887 && out <= 205887);
        }
    }
    for (int32_t a = -128; a <= 127; ++a) {
        for (int32_t b = -128; b <= 127; ++b) {
            int32_t reverse, shifted, delta;
            CHECK(pc_angle_midpoint_q(a, b, &out));
            CHECK(out == reference(a, b));
            CHECK(pc_angle_midpoint_q(b, a, &reverse) && reverse == out);
            CHECK(out == compose(a, b));
            CHECK(pc_angle_midpoint_q(a + 411775, b, &shifted) && shifted == out);
            CHECK(pc_angle_midpoint_q(a, b + 411775, &shifted) && shifted == out);
            CHECK(pc_angle_sub_wrap_q(b, a, &delta));
            CHECK(out == wrap_reference((int64_t)a + delta / 2 -
                  ((delta < 0 && delta % 2 != 0) ? 1 : 0)));
        }
    }
    for (unsigned i = 0; i < 100000; ++i) {
        int64_t va, vb;
        int32_t a, b, reverse, alias;
        state = state * UINT32_C(1664525) + UINT32_C(1013904223);
        va = state <= INT32_MAX ? (int64_t)state : (int64_t)state - INT64_C(4294967296);
        state = state * UINT32_C(1664525) + UINT32_C(1013904223);
        vb = state <= INT32_MAX ? (int64_t)state : (int64_t)state - INT64_C(4294967296);
        a = (int32_t)va; b = (int32_t)vb;
        CHECK(pc_angle_midpoint_q(a, b, &out));
        CHECK(out == reference(a, b));
        CHECK(out == compose(a, b));
        CHECK(out >= -205887 && out <= 205887);
        CHECK(pc_angle_midpoint_q(b, a, &reverse) && reverse == out);
        alias = a;
        CHECK(pc_angle_midpoint_q(alias, b, &alias) && alias == out);
    }
    return 0;
}
