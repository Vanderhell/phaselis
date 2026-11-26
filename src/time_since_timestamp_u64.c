#include <phaselis/time_since_timestamp_u64.h>

bool phaselis_time_since_timestamp_u64(uint64_t now, uint64_t timestamp,
                                 uint64_t *age)
{
    if (age == 0 || timestamp > now) return false;
    *age = now - timestamp;
    return true;
}
