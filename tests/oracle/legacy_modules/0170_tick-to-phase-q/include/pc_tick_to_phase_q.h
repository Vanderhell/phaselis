#ifndef RM_TICK_TO_PHASE_Q_H
#define RM_TICK_TO_PHASE_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Map tick [0,ticks_per_cycle) to unsigned Q0.32 phase [0,1). */
bool pc_tick_to_phase_q(uint32_t tick, uint32_t ticks_per_cycle,
                        uint32_t *phase_q0_32);
#endif
