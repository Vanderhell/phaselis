#include <phaselis/circular_span_min_q.h>

#include <stddef.h>
#include <stdint.h>

#define ANGLE_PERIOD INT64_C(411775)
#define ANGLE_HALF_PERIOD INT64_C(205887)

static int64_t normalize_residue(int32_t angle_q16)
{
    int64_t residue = (int64_t)angle_q16 % ANGLE_PERIOD;
    if (residue < 0) {
        residue += ANGLE_PERIOD;
    }
    return residue;
}

static int32_t residue_to_signed(int64_t residue)
{
    int64_t signed_value = residue;
    if (signed_value > ANGLE_HALF_PERIOD) {
        signed_value -= ANGLE_PERIOD;
    }
    return (int32_t)signed_value;
}

bool phaselis_circular_span_min_q(const int32_t *angles_q16, uint8_t count,
                            phaselis_circular_span_min_q_result *result)
{
    uint32_t residues[PHASELIS_CIRCULAR_SPAN_MIN_Q_MAX_COUNT];
    uint32_t selected_start = 0u;
    uint32_t best_width = (uint32_t)ANGLE_PERIOD;
    uint8_t unique_count = 0u;
    uint8_t i;

    if (angles_q16 == NULL || result == NULL || count == 0u ||
        count > PHASELIS_CIRCULAR_SPAN_MIN_Q_MAX_COUNT) {
        return false;
    }

    for (i = 0u; i < count; ++i) {
        residues[i] = (uint32_t)normalize_residue(angles_q16[i]);
    }

    for (i = 1u; i < count; ++i) {
        uint32_t value = residues[i];
        uint8_t position = i;
        while (position > 0u && residues[position - 1u] > value) {
            residues[position] = residues[position - 1u];
            --position;
        }
        residues[position] = value;
    }

    for (i = 0u; i < count; ++i) {
        if (unique_count == 0u || residues[i] != residues[unique_count - 1u]) {
            residues[unique_count++] = residues[i];
        }
    }

    if (unique_count == 1u) {
        selected_start = residues[0];
        best_width = 0u;
    } else {
        for (i = 0u; i < unique_count; ++i) {
            uint8_t next = (uint8_t)(i + 1u);
            uint32_t gap;
            uint32_t start;
            uint32_t width;
            int32_t signed_start;
            if (next == unique_count) {
                next = 0u;
                gap = residues[0] + (uint32_t)ANGLE_PERIOD - residues[i];
            } else {
                gap = residues[next] - residues[i];
            }
            start = residues[next];
            width = (uint32_t)ANGLE_PERIOD - gap;
            signed_start = residue_to_signed((int64_t)start);
            if (width < best_width ||
                (width == best_width && signed_start < residue_to_signed((int64_t)selected_start))) {
                selected_start = start;
                best_width = width;
            }
        }
    }

    {
        uint32_t end = selected_start + best_width;
        phaselis_circular_span_min_q_result value;
        if (end >= (uint32_t)ANGLE_PERIOD) {
            end -= (uint32_t)ANGLE_PERIOD;
        }
        value.start_q16 = residue_to_signed((int64_t)selected_start);
        value.end_q16 = residue_to_signed((int64_t)end);
        value.width_q16 = best_width;
        *result = value;
    }
    return true;
}
