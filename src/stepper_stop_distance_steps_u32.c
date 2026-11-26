#include <phaselis/stepper_stop_distance_steps_u32.h>
#include <stddef.h>

bool phaselis_stepper_stop_distance_steps_u32(int32_t velocity, int32_t deceleration,
                                         uint32_t *steps)
{
    const int64_t signed_velocity = velocity;
    uint64_t speed, numerator, denominator, quotient;
    if (steps == NULL) return false;
    speed = signed_velocity < 0 ? (uint64_t)(-signed_velocity)
                                : (uint64_t)signed_velocity;
    if (speed == 0u) {
        *steps = 0u;
        return true;
    }
    if (deceleration <= 0) return false;
    numerator = speed * speed;
    denominator = UINT64_C(2) * (uint64_t)(uint32_t)deceleration * UINT64_C(65536);
    quotient = numerator / denominator;
    if (numerator % denominator != 0u) ++quotient;
    if (quotient > UINT32_MAX) return false;
    *steps = (uint32_t)quotient;
    return true;
}
