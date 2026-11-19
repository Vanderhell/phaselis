#ifndef RM_PHASE_TO_TICK_U32_H
#define RM_PHASE_TO_TICK_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Map unsigned Q0.32 phase [0,1) to a tick in [0,ticks_per_cycle). */
bool pc_phase_to_tick_u32(uint32_t phase_q0_32, uint32_t ticks_per_cycle,
                          uint32_t *tick);
#endif
