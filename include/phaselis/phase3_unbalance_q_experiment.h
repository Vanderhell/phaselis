#ifndef PHASELIS_PHASE3_UNBALANCE_Q_EXPERIMENT_H
#define PHASELIS_PHASE3_UNBALANCE_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* NEMA-style magnitude unbalance as a nearest-even Q16.16 fraction. */
bool phaselis_phase3_unbalance_q_experiment(uint32_t phase_a, uint32_t phase_b,
                                      uint32_t phase_c, uint32_t *out_q16);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_PHASE3_UNBALANCE_Q_EXPERIMENT_H */
