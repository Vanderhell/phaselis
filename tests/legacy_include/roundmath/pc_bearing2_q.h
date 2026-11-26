#ifndef RM_BEARING2_Q_H
#define RM_BEARING2_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_bearing2_q(int32_t origin_x, int32_t origin_y,
                   int32_t target_x, int32_t target_y,
                   uint32_t *bearing_turns_q0_32);
#endif
