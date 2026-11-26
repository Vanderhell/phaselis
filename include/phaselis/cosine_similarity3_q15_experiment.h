#ifndef PHASELIS_COSINE_SIMILARITY3_Q15_EXPERIMENT_H
#define PHASELIS_COSINE_SIMILARITY3_Q15_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool phaselis_cosine_similarity3_q15_experiment(int32_t ax,int32_t ay,int32_t az,
                                          int32_t bx,int32_t by,int32_t bz,
                                          int32_t *cosine_q15);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_COSINE_SIMILARITY3_Q15_EXPERIMENT_H */
