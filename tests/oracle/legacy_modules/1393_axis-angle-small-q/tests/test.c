#include "../include/pc_axis_angle_small_q.h"
#include <stddef.h>
#include <stdint.h>
#define ONE INT32_C(1073741824)
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    int32_t axis[3] = { 0, 0, ONE };
    int32_t q[4] = { 71, 72, 73, 74 };
    uint32_t seed = UINT32_C(1393);
    unsigned n;

    CHECK(!pc_axis_angle_small_q(NULL, 0, q));
    CHECK(!pc_axis_angle_small_q(axis, 0, NULL));
    CHECK(pc_axis_angle_small_q(axis, 0, q));
    CHECK(q[0] == ONE && q[1] == 0 && q[2] == 0 && q[3] == 0);
    CHECK(pc_axis_angle_small_q(axis, 655, q));
    CHECK(q[0] > INT32_C(1073720000) && q[3] > 0);
    {
        int32_t positive_q[4];
        int32_t negative_q[4];
        CHECK(pc_axis_angle_small_q(axis, 655, positive_q));
        CHECK(pc_axis_angle_small_q(axis, -655, negative_q));
        CHECK(negative_q[0] == positive_q[0]);
        CHECK(negative_q[1] == 0 && negative_q[2] == 0);
        CHECK(negative_q[3] == -positive_q[3]);
    }
    CHECK(!pc_axis_angle_small_q(axis, 656, q));
    CHECK(!pc_axis_angle_small_q(axis, -656, q));

    axis[0] = axis[1] = axis[2] = 0;
    q[0] = 71;
    CHECK(!pc_axis_angle_small_q(axis, 0, q) && q[0] == 71);
    axis[2] = ONE / 2;
    CHECK(!pc_axis_angle_small_q(axis, 10, q) && q[0] == 71);
    axis[2] = 0;
    axis[0] = ONE + 1;
    CHECK(!pc_axis_angle_small_q(axis, 10, q) && q[0] == 71);

    axis[0] = 0;
    axis[2] = ONE;
    for (n = 0; n < 10000u; ++n) {
        int32_t angle;
        seed = seed * UINT32_C(1664525) + UINT32_C(1013904223);
        angle = (int32_t)(seed % UINT32_C(1311)) - 655;
        CHECK(pc_axis_angle_small_q(axis, angle, q));
        CHECK(q[0] > 0);
    }
    return 0;
}