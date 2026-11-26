#include <phaselis/sector_angle_center_q.h>

bool phaselis_sector_angle_center_q(uint32_t start_turns_q0_32,
                              uint32_t end_turns_q0_32,
                              uint32_t *center_turns_q0_32)
{
    uint32_t span;

    if (center_turns_q0_32 == (uint32_t *)0) {
        return false;
    }

    span = end_turns_q0_32 - start_turns_q0_32;
    *center_turns_q0_32 = start_turns_q0_32 + (span / UINT32_C(2));
    return true;
}
