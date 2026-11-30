#include <stddef.h>
#include "../include/pc_circular_span_min_q.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static int32_t wrap_signed(int64_t residue)
{
    int64_t value = residue % INT64_C(411775);
    if (value < 0) value += INT64_C(411775);
    if (value > INT64_C(205887)) value -= INT64_C(411775);
    return (int32_t)value;
}

int main(void)
{
    pc_circular_span_min_q_result result = { 17, 18, 19u };
    int32_t values[RM_CIRCULAR_SPAN_MIN_Q_MAX_COUNT];
    unsigned mask;
    uint32_t state = UINT32_C(0x6a09e667);
    unsigned trial;

    CHECK(!pc_circular_span_min_q(NULL, 1u, &result));
    CHECK(!pc_circular_span_min_q(values, 0u, &result));
    CHECK(!pc_circular_span_min_q(values, 65u, &result));
    CHECK(!pc_circular_span_min_q(values, 1u, NULL));
    CHECK(result.start_q16 == 17 && result.end_q16 == 18 && result.width_q16 == 19u);

    values[0] = wrap_signed(0);
    values[1] = wrap_signed(200000);
    values[2] = wrap_signed(400000);
    CHECK(pc_circular_span_min_q(values, 3u, &result));
    CHECK(result.start_q16 == -11775);
    CHECK(result.end_q16 == 200000);
    CHECK(result.width_q16 == 211775u);

    values[0] = INT32_MIN;
    values[1] = INT32_MIN + 411775;
    CHECK(pc_circular_span_min_q(values, 2u, &result));
    CHECK(result.width_q16 == 0u);
    CHECK(result.start_q16 == wrap_signed(values[0]));
    CHECK(result.end_q16 == result.start_q16);

    for (mask = 1u; mask < 256u; ++mask) {
        uint8_t n = 0u;
        unsigned code;
        for (code = 0u; code < 8u; ++code) {
            if ((mask & (1u << code)) != 0u) values[n++] = wrap_signed((int64_t)code);
        }
        CHECK(pc_circular_span_min_q(values, n, &result));
        CHECK(result.width_q16 <= 7u);
        {
            int64_t delta = ((int64_t)result.end_q16 - result.start_q16) % INT64_C(411775);
            if (delta < 0) delta += INT64_C(411775);
            CHECK((uint32_t)delta == result.width_q16);
        }
        for (code = 0u; code < n; ++code) {
            int64_t delta = ((int64_t)values[code] - result.start_q16) % INT64_C(411775);
            if (delta < 0) delta += INT64_C(411775);
            if ((uint32_t)delta > result.width_q16) {
                fprintf(stderr, "mask=%u code=%u delta=%lld start=%ld width=%u\n",
                        mask, code, (long long)delta, (long)result.start_q16,
                        (unsigned)result.width_q16);
                return __LINE__;
            }
        }
    }

    for (trial = 0u; trial < 100000u; ++trial) {
        uint8_t n = (uint8_t)(1u + (trial % RM_CIRCULAR_SPAN_MIN_Q_MAX_COUNT));
        uint8_t i;
        pc_circular_span_min_q_result base;
        pc_circular_span_min_q_result rotated;
        for (i = 0u; i < n; ++i) {
            state = state * UINT32_C(1664525) + UINT32_C(1013904223);
            values[i] = (int32_t)state;
        }
        CHECK(pc_circular_span_min_q(values, n, &base));
        for (i = 0u; i < n; ++i) values[i] = wrap_signed((int64_t)values[i] + INT64_C(12345));
        CHECK(pc_circular_span_min_q(values, n, &rotated));
        CHECK(rotated.width_q16 == base.width_q16);
        /* A rotation can change which equally minimal gap wins the documented
         * tie-break, so endpoints need not rotate identically. The invariant
         * is that the returned minimal width is preserved. */
    }

    {
        int32_t edge[] = { INT32_MIN, INT32_MAX, -823550, -411776, -411775,
                           -205888, -205887, -1, 0, 1, 205887, 205888,
                           411774, 411775, 411776, 823550 };
        CHECK(pc_circular_span_min_q(edge, (uint8_t)(sizeof edge / sizeof edge[0]), &result));
        CHECK(result.width_q16 == 282910u);
    }
    return 0;
}
