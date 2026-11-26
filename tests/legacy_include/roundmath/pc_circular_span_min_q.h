#ifndef RM_CIRCULAR_SPAN_MIN_Q_H
#define RM_CIRCULAR_SPAN_MIN_Q_H

#include <stdbool.h>
#include <stdint.h>

#define RM_CIRCULAR_SPAN_MIN_Q_MAX_COUNT UINT8_C(64)

typedef struct pc_circular_span_min_q_result {
    int32_t start_q16;
    int32_t end_q16;
    uint32_t width_q16;
} pc_circular_span_min_q_result;

/* Find the shortest clockwise arc containing Q16.16-radian angles.
 * On tied shortest arcs, select the one with the smallest signed start.
 * Valid count is 1..64; invalid calls return false and preserve result. */
bool pc_circular_span_min_q(const int32_t *angles_q16, uint8_t count,
                            pc_circular_span_min_q_result *result);

#endif
