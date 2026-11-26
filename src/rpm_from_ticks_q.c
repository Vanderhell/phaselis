#include <phaselis/rpm_from_ticks_q.h>
#include <stddef.h>

bool phaselis_rpm_from_ticks_q(uint32_t timer_hz, uint32_t period_ticks,
                         uint32_t counts_per_revolution, uint32_t *rpm_q16)
{
    uint64_t numerator, denominator, quotient, remainder, half;
    if (rpm_q16 == NULL || period_ticks == 0u || counts_per_revolution == 0u)
        return false;
    numerator = (uint64_t)timer_hz * UINT64_C(60) * UINT64_C(65536);
    denominator = (uint64_t)period_ticks * counts_per_revolution;
    quotient = numerator / denominator;
    remainder = numerator % denominator;
    half = denominator / 2u;
    if (remainder > half ||
        ((denominator & 1u) == 0u && remainder == half &&
         (quotient & 1u) != 0u)) ++quotient;
    if (quotient > UINT32_MAX) return false;
    *rpm_q16 = (uint32_t)quotient;
    return true;
}
