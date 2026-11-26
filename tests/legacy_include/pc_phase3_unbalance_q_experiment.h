#ifndef RM_PHASE3_UNBALANCE_Q_EXPERIMENT_H
#define RM_PHASE3_UNBALANCE_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
/* NEMA-style magnitude unbalance as a nearest-even Q16.16 fraction. */
bool pc_phase3_unbalance_q_experiment(uint32_t phase_a, uint32_t phase_b,
                                      uint32_t phase_c, uint32_t *out_q16);
#endif
