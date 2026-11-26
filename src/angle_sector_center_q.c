#include <phaselis/angle_sector_center_q.h>

#include <stdint.h>

bool phaselis_angle_sector_center_q(uint32_t sector_index,
                              uint32_t sector_count,
                              uint32_t *center_phase_q0_32)
{
    uint64_t numerator;
    uint64_t quotient;
    uint64_t remainder;

    if (center_phase_q0_32 == 0 || sector_count == 0u ||
        sector_index >= sector_count) {
        return false;
    }

    numerator = (((uint64_t)sector_index * UINT64_C(2)) + UINT64_C(1)) << 31;
    quotient = numerator / sector_count;
    remainder = numerator % sector_count;
    if (remainder * UINT64_C(2) > sector_count ||
        (remainder * UINT64_C(2) == sector_count && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }

    *center_phase_q0_32 = (uint32_t)quotient;
    return true;
}
