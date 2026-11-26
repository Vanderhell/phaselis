#ifndef RM_SECTOR_ANGLE_CENTER_Q_H
#define RM_SECTOR_ANGLE_CENTER_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Q0.32 turns; the sector follows the counter-clockwise arc start -> end. */
bool pc_sector_angle_center_q(uint32_t start_turns_q0_32,
                              uint32_t end_turns_q0_32,
                              uint32_t *center_turns_q0_32);

#endif
