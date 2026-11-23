#include "pc_stepper_stop_distance_steps_u32.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>

static uint32_t next(uint32_t *s)
{
    *s = *s * UINT32_C(1664525) + UINT32_C(1013904223);
    return *s;
}

static int compare(int32_t v, int32_t a)
{
    uint32_t direct = UINT32_C(0x12345678);
    uint64_t expected = 0u;
    int expected_ok = 1;
    const int direct_ok = pc_stepper_stop_distance_steps_u32(v, a, &direct);
    if (v != 0) {
        uint64_t speed;
        uint64_t numerator, denominator, quotient;
        if (a <= 0) expected_ok = 0;
        else {
            speed = v < 0 ? (uint64_t)(-(int64_t)v) : (uint64_t)v;
            numerator = speed * speed;
            denominator = UINT64_C(2) * (uint64_t)(uint32_t)a * UINT64_C(65536);
            quotient = numerator / denominator;
            if (numerator % denominator != 0u) ++quotient;
            expected = quotient;
            if (expected > UINT32_MAX) expected_ok = 0;
        }
    }
    if (direct_ok != expected_ok) return 0;
    if (!expected_ok) return direct == UINT32_C(0x12345678);
    return direct == (uint32_t)expected;
}

int main(void)
{
    const int32_t v[] = {INT32_MIN, INT32_MIN + 1, -65537, -65536, -1,
                         0, 1, 65536, 65537, INT32_MAX - 1, INT32_MAX};
    const int32_t a[] = {INT32_MIN, -1, 0, 1, 2, 65535, 65536,
                         131072, INT32_MAX};
    const int32_t sweep_a[] = {1, 2, 65536, INT32_MAX};
    uint32_t seed = UINT32_C(2770);
    unsigned i, j;
    int32_t small_v;
    uint32_t preserved = 77u;
    if (pc_stepper_stop_distance_steps_u32(1, 1, NULL)) return 3;
    if (pc_stepper_stop_distance_steps_u32(1, 0, &preserved) ||
        preserved != 77u) return 4;
    if (!pc_stepper_stop_distance_steps_u32(0, 0, &preserved) ||
        preserved != 0u) return 5;
    for (i = 0; i < sizeof v / sizeof v[0]; ++i)
        for (j = 0; j < sizeof a / sizeof a[0]; ++j)
            if (!compare(v[i], a[j])) return 1;
    for (small_v = -32768; small_v <= 32767; ++small_v)
        for (i = 0; i < sizeof sweep_a / sizeof sweep_a[0]; ++i)
            if (!compare(small_v, sweep_a[i])) return 6;
    for (i = 0; i < 100000u; ++i) {
        const int32_t velocity = (int32_t)next(&seed);
        const int32_t decel = (int32_t)(next(&seed) & UINT32_C(0x7fffffff));
        if (!compare(velocity, decel)) return 2;
    }
    return 0;
}
