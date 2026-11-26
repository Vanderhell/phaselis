#ifndef PHASELIS_BEARING2_Q_H
#define PHASELIS_BEARING2_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool phaselis_bearing2_q(int32_t origin_x, int32_t origin_y,
                   int32_t target_x, int32_t target_y,
                   uint32_t *bearing_turns_q0_32);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_BEARING2_Q_H */
