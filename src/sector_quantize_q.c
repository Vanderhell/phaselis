#include <phaselis/sector_quantize_q.h>
#include <stddef.h>

bool phaselis_sector_quantize_q(uint32_t phase_turns_q0_32,
                          uint32_t sector_count,
                          uint32_t *sector_index)
{
    uint64_t product;
    uint64_t rounded;
    uint32_t result;

    if ((sector_index == NULL) || (sector_count == 0u)) {
        return false;
    }

    product = (uint64_t)phase_turns_q0_32 * (uint64_t)sector_count;
    rounded = (product + UINT64_C(0x80000000)) >> 32;
    result = (uint32_t)rounded;
    if (result == sector_count) {
        result = 0u;
    }
    *sector_index = result;
    return true;
}
