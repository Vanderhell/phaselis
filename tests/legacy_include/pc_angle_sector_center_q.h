#ifndef RM_ANGLE_SECTOR_CENTER_Q_H
#define RM_ANGLE_SECTOR_CENTER_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Return the nearest Q0.32 turn code to the ideal center of a sector. */
bool pc_angle_sector_center_q(uint32_t sector_index,
                              uint32_t sector_count,
                              uint32_t *center_phase_q0_32);

#endif
