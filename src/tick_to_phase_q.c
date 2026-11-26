#include <phaselis/tick_to_phase_q.h>
#include <stddef.h>
bool phaselis_tick_to_phase_q(uint32_t tick, uint32_t ticks_per_cycle,
                        uint32_t *phase_q0_32)
{
    uint64_t scaled;
    uint64_t quotient;
    uint32_t remainder;
    if (phase_q0_32 == NULL || ticks_per_cycle == 0u || tick >= ticks_per_cycle)
        return false;
    scaled = (uint64_t)tick << 32;
    quotient = scaled / ticks_per_cycle;
    remainder = (uint32_t)(scaled % ticks_per_cycle);
    if (remainder != 0u) ++quotient;
    *phase_q0_32 = (uint32_t)quotient;
    return true;
}
