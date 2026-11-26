#ifndef PHASELIS_Q_HYPOT3_H
#define PHASELIS_Q_HYPOT3_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Nearest-even Euclidean norm of three same-scale signed Q raw values. */
bool phaselis_q_hypot3(int32_t x, int32_t y, int32_t z, int32_t *out);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_Q_HYPOT3_H */
