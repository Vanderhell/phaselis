#ifndef PHASELIS_TIME_SINCE_TIMESTAMP_U64_H
#define PHASELIS_TIME_SINCE_TIMESTAMP_U64_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Store now-timestamp for ordinary non-wrapping uint64 monotonic values.
 * False for future timestamp or null output; failure preserves output. */
bool phaselis_time_since_timestamp_u64(uint64_t now, uint64_t timestamp,
                                 uint64_t *age);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_TIME_SINCE_TIMESTAMP_U64_H */
