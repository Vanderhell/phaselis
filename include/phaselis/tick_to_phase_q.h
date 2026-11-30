#ifndef PHASELIS_TICK_TO_PHASE_Q_H
#define PHASELIS_TICK_TO_PHASE_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Map tick [0,ticks_per_cycle) to unsigned Q0.32 phase [0,1), using ceiling\n * quantization of tick * 2^32 / ticks_per_cycle. */
bool phaselis_tick_to_phase_q(uint32_t tick, uint32_t ticks_per_cycle,
                        uint32_t *phase_q0_32);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_TICK_TO_PHASE_Q_H */
