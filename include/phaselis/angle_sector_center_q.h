#ifndef PHASELIS_ANGLE_SECTOR_CENTER_Q_H
#define PHASELIS_ANGLE_SECTOR_CENTER_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Return the nearest Q0.32 turn code to the ideal center of a sector. */
bool phaselis_angle_sector_center_q(uint32_t sector_index,
                              uint32_t sector_count,
                              uint32_t *center_phase_q0_32);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_ANGLE_SECTOR_CENTER_Q_H */
