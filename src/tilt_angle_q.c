#include <phaselis/tilt_angle_q.h>
#include <phaselis/bearing2_q.h>
#include <phaselis/q_hypot3.h>
#include <stddef.h>

#define ONE INT32_C(1073741824)

bool phaselis_tilt_angle_q(const int32_t v[3], uint32_t *tilt)
{
    int32_t scaled[3], horizontal;
    uint64_t largest = 0u;
    unsigned scale_bits = 0u;
    uint32_t result;

    if (v == NULL || tilt == NULL) return false;
    for (unsigned i = 0u; i < 3u; ++i) {
        uint64_t magnitude;
        if (v[i] < -ONE || v[i] > ONE) return false;
        magnitude = v[i] < 0 ? (uint64_t)(-(int64_t)v[i]) : (uint64_t)v[i];
        if (magnitude > largest) largest = magnitude;
    }
    if (largest == 0u) return false;
    while (largest < UINT64_C(536870912)) {
        largest *= 2u;
        ++scale_bits;
    }
    for (unsigned i = 0u; i < 3u; ++i)
        scaled[i] = (int32_t)((int64_t)v[i] * (INT64_C(1) << scale_bits));

    if (scaled[0] == 0 && scaled[1] == 0) {
        result = scaled[2] > 0 ? 0u : UINT32_C(0x80000000);
    } else {
        if (!phaselis_q_hypot3(scaled[0], scaled[1], 0, &horizontal) ||
            !phaselis_bearing2_q(0, 0, scaled[2], horizontal, &result)) return false;
    }
    *tilt = result;
    return true;
}
