#include <phaselis/phase3_unbalance_q_experiment.h>

static uint64_t magnitude_i64(int64_t value)
{
    return (uint64_t)(value < 0 ? -value : value);
}

bool phaselis_phase3_unbalance_q_experiment(uint32_t phase_a, uint32_t phase_b,
                                      uint32_t phase_c, uint32_t *out_q16)
{
    const uint64_t sum = (uint64_t)phase_a + phase_b + phase_c;
    uint64_t deviation = magnitude_i64((int64_t)(UINT64_C(3) * phase_a) - (int64_t)sum);
    const uint64_t deviation_b = magnitude_i64((int64_t)(UINT64_C(3) * phase_b) - (int64_t)sum);
    const uint64_t deviation_c = magnitude_i64((int64_t)(UINT64_C(3) * phase_c) - (int64_t)sum);
    uint64_t scaled;
    uint64_t quotient;
    uint64_t remainder;

    if ((out_q16 == 0) || (sum == 0)) return false;
    if (deviation_b > deviation) deviation = deviation_b;
    if (deviation_c > deviation) deviation = deviation_c;

    scaled = deviation << 16;
    quotient = scaled / sum;
    remainder = scaled % sum;
    if ((remainder > sum - remainder) ||
        ((remainder == sum - remainder) && ((quotient & UINT64_C(1)) != 0))) {
        ++quotient;
    }
    *out_q16 = (uint32_t)quotient;
    return true;
}
