#include <stddef.h>
#include <phaselis/circular_span_min_q.h>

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
    phaselis_circular_span_min_q_result result = { 17, 18, 19u };
    int32_t values[PHASELIS_CIRCULAR_SPAN_MIN_Q_MAX_COUNT];
    unsigned mask;
    uint32_t state = UINT32_C(0x6a09e667);
    unsigned trial;

    CHECK(!phaselis_circular_span_min_q(NULL, 1u, &result));
    CHECK(!phaselis_circular_span_min_q(values, 0u, &result));
    CHECK(!phaselis_circular_span_min_q(values, 65u, &result));
    CHECK(!phaselis_circular_span_min_q(values, 1u, NULL));
    CHECK(result.start_q16 == 17 && result.end_q16 == 18 && result.width_q16 == 19u);

    values[0] = wrap_signed(0);
    values[1] = wrap_signed(200000);
    values[2] = wrap_signed(400000);
    CHECK(phaselis_circular_span_min_q(values, 3u, &result));
    CHECK(result.start_q16 == -11775);
    CHECK(result.end_q16 == 200000);
    CHECK(result.width_q16 == 211775u);

    values[0] = INT32_MIN;
    values[1] = INT32_MIN + 411775;
    CHECK(phaselis_circular_span_min_q(values, 2u, &result));
    CHECK(result.width_q16 == 0u);

    for (mask = 1u; mask < 256u; ++mask) {
        uint8_t n = 0u;
        unsigned code;
        for (code = 0u; code < 8u; ++code) {
            if ((mask & (1u << code)) != 0u) values[n++] = wrap_signed((int64_t)code);
        }
        CHECK(phaselis_circular_span_min_q(values, n, &result));
        CHECK(result.width_q16 <= 7u);
        CHECK((uint32_t)(((int64_t)result.end_q16 - result.start_q16 + INT64_C(411775)) %
                         INT64_C(411775)) == result.width_q16);
        for (code = 0u; code < n; ++code) {
            int64_t input_residue = (int64_t)values[code] % INT64_C(411775);
            int64_t delta;
            if (input_residue < 0) input_residue += INT64_C(411775);
            delta = (input_residue - (int64_t)result.start_q16) %
                    INT64_C(411775);
            if (delta < 0) delta += INT64_C(411775);
            CHECK((uint32_t)delta <= result.width_q16);
        }
    }

    for (trial = 0u; trial < 100000u; ++trial) {
        uint8_t n = (uint8_t)(1u + (trial % PHASELIS_CIRCULAR_SPAN_MIN_Q_MAX_COUNT));
        uint8_t i;
        phaselis_circular_span_min_q_result base;
        phaselis_circular_span_min_q_result rotated;
        for (i = 0u; i < n; ++i) {
            state = state * UINT32_C(1664525) + UINT32_C(1013904223);
            values[i] = (int32_t)state;
        }
        CHECK(phaselis_circular_span_min_q(values, n, &base));
        for (i = 0u; i < n; ++i) values[i] = wrap_signed((int64_t)values[i] + INT64_C(12345));
        CHECK(phaselis_circular_span_min_q(values, n, &rotated));
        CHECK(rotated.width_q16 == base.width_q16);
        for (i = 0u; i < n; ++i) {
            int64_t residue = (int64_t)values[i] % INT64_C(411775);
            int64_t delta;
            if (residue < 0) residue += INT64_C(411775);
            delta = (residue - (int64_t)rotated.start_q16) %
                    INT64_C(411775);
            if (delta < 0) delta += INT64_C(411775);
            CHECK((uint32_t)delta <= rotated.width_q16);
        }
    }

    {
        int32_t edge[] = { INT32_MIN, INT32_MAX, -823550, -411776, -411775,
                           -205888, -205887, -1, 0, 1, 205887, 205888,
                           411774, 411775, 411776, 823550 };
        CHECK(phaselis_circular_span_min_q(edge, (uint8_t)(sizeof edge / sizeof edge[0]), &result));
        CHECK(result.width_q16 == 282910u);
    }
    return 0;
}
