#ifndef PHASELIS_Q_NORMALIZE_VECTOR3_EXPERIMENT_H
#define PHASELIS_Q_NORMALIZE_VECTOR3_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool phaselis_q_normalize_vector3_experiment(int32_t x,int32_t y,int32_t z,int32_t *x_q15,int32_t *y_q15,int32_t *z_q15);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_Q_NORMALIZE_VECTOR3_EXPERIMENT_H */
