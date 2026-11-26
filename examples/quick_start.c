#include <phaselis/tick_to_phase_q.h>

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t phase_q0_32;

    if (!phaselis_tick_to_phase_q(250u, 1000u, &phase_q0_32)) {
        return 1;
    }

    (void)printf("phase = 0x%08" PRIx32 " turns (Q0.32)\n", phase_q0_32);
    return 0;
}
