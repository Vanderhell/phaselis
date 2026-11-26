#ifndef PHASELIS_SECTOR_ANGLE_CENTER_Q_H
#define PHASELIS_SECTOR_ANGLE_CENTER_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Q0.32 turns; the sector follows the counter-clockwise arc start -> end. */
bool phaselis_sector_angle_center_q(uint32_t start_turns_q0_32,
                              uint32_t end_turns_q0_32,
                              uint32_t *center_turns_q0_32);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_SECTOR_ANGLE_CENTER_Q_H */
