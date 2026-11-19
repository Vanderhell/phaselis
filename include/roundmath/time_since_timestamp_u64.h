#ifndef RM_TIME_SINCE_TIMESTAMP_U64_H
#define RM_TIME_SINCE_TIMESTAMP_U64_H
#include <stdbool.h>
#include <stdint.h>
/* Store now-timestamp for ordinary non-wrapping uint64 monotonic values.
 * False for future timestamp or null output; failure preserves output. */
bool pc_time_since_timestamp_u64(uint64_t now, uint64_t timestamp,
                                 uint64_t *age);
#endif
