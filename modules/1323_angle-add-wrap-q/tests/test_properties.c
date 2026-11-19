#include "pc_angle_add_wrap_q.h"
#include "../../1321_rm_angle_wrap_signed_q/implementation/pc_angle_wrap_signed_q.h"

#include <limits.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

static int32_t reference(int32_t a, int32_t b)
{
    int64_t total = (int64_t)a + (int64_t)b;
    int64_t r = (total + INT64_C(205887)) % INT64_C(411775);
    if (r < 0) r += INT64_C(411775);
    return (int32_t)(r - INT64_C(205887));
}

static int32_t compose(int32_t a, int32_t b)
{
    int32_t wa, wb, result;
    if (!pc_angle_wrap_signed_q(a, &wa) ||
        !pc_angle_wrap_signed_q(b, &wb) ||
        !pc_angle_wrap_signed_q(wa + wb, &result)) return INT32_MIN;
    return result;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -411776,
        -411775, -205888, -205887, -1, 0, 1, 205887, 205888,
        411774, 411775, INT32_MAX - 1, INT32_MAX};
    int32_t out = 17;
    uint32_t state = UINT32_C(0x7f4a7c15);
    CHECK(!pc_angle_add_wrap_q(1, 2, 0));
    CHECK(out == 17);
    for (unsigned i = 0; i < sizeof edge / sizeof edge[0]; ++i) {
        for (unsigned j = 0; j < sizeof edge / sizeof edge[0]; ++j) {
            CHECK(pc_angle_add_wrap_q(edge[i], edge[j], &out));
            CHECK(out == reference(edge[i], edge[j]));
            CHECK(out == compose(edge[i], edge[j]));
        }
    }
    for (int32_t a = -128; a <= 127; ++a) {
        for (int32_t b = -128; b <= 127; ++b) {
            int32_t swapped;
            int32_t period_shifted;
            CHECK(pc_angle_add_wrap_q(a, b, &out));
            CHECK(out == reference(a, b));
            CHECK(out >= -205887 && out <= 205887);
            CHECK(pc_angle_add_wrap_q(b, a, &swapped) && swapped == out);
            CHECK(out == compose(a, b));
            CHECK(pc_angle_add_wrap_q(a + 411775, b, &period_shifted));
            CHECK(period_shifted == out);
            CHECK(pc_angle_add_wrap_q(a, b + 411775, &period_shifted));
            CHECK(period_shifted == out);
        }
    }
    for (unsigned i = 0; i < 100000; ++i) {
        int32_t a, b, c, ab, ba, left, bc, right;
        int64_t va, vb, vc;
        state = state * UINT32_C(1664525) + UINT32_C(1013904223);
        va = state <= INT32_MAX ? (int64_t)state : (int64_t)state - INT64_C(4294967296);
        state = state * UINT32_C(1664525) + UINT32_C(1013904223);
        vb = state <= INT32_MAX ? (int64_t)state : (int64_t)state - INT64_C(4294967296);
        state = state * UINT32_C(1664525) + UINT32_C(1013904223);
        vc = state <= INT32_MAX ? (int64_t)state : (int64_t)state - INT64_C(4294967296);
        a = (int32_t)va; b = (int32_t)vb; c = (int32_t)vc;
        CHECK(pc_angle_add_wrap_q(a, b, &out));
        CHECK(out == reference(a, b));
        CHECK(out >= -205887 && out <= 205887);
        CHECK(out == compose(a, b));
        CHECK(pc_angle_add_wrap_q(b, a, &ba) && ba == out);
        CHECK(pc_angle_add_wrap_q(a, b, &ab));
        CHECK(pc_angle_add_wrap_q(ab, c, &left));
        CHECK(pc_angle_add_wrap_q(b, c, &bc));
        CHECK(pc_angle_add_wrap_q(a, bc, &right) && right == left);
    }
    {
        int32_t acc = 0;
        int64_t exact = 0;
        for (unsigned i = 0; i < 1000000; ++i) {
            int32_t step = (i % 7u == 0u) ? -205887 :
                           (i % 5u == 0u) ? 205887 : (int32_t)(i % 257u) - 128;
            CHECK(pc_angle_add_wrap_q(acc, step, &acc));
            exact += step;
            {
                int64_t r = (exact + INT64_C(205887)) % INT64_C(411775);
                if (r < 0) r += INT64_C(411775);
                CHECK(acc == (int32_t)(r - INT64_C(205887)));
            }
        }
    }
    return 0;
}
