#include <phaselis/circular_span_min_q.h>

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    unsigned count;
    while (scanf("%u", &count) == 1) {
        int32_t values[PHASELIS_CIRCULAR_SPAN_MIN_Q_MAX_COUNT];
        unsigned i;
        phaselis_circular_span_min_q_result result;
        if (count == 0u || count > PHASELIS_CIRCULAR_SPAN_MIN_Q_MAX_COUNT) {
            return 2;
        }
        for (i = 0u; i < count; ++i) {
            int64_t parsed;
            if (scanf("%" SCNd64, &parsed) != 1 || parsed < INT32_MIN || parsed > INT32_MAX) {
                return 3;
            }
            values[i] = (int32_t)parsed;
        }
        if (!phaselis_circular_span_min_q(values, (uint8_t)count, &result)) {
            return 4;
        }
        printf("%" PRId32 " %" PRId32 " %" PRIu32 "\n",
               result.start_q16, result.end_q16, result.width_q16);
    }
    return 0;
}
