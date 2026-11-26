#include <phaselis/dds_index_to_phase_u32.h>
#include <stddef.h>
bool phaselis_dds_index_to_phase_u32(uint32_t index, uint32_t count,
                               uint32_t *phase_q0_32)
{
    if (phase_q0_32 == NULL || count == 0u || index >= count) return false;
    *phase_q0_32 = (uint32_t)(((uint64_t)index << 32) / count);
    return true;
}
