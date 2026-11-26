#ifndef PHASELIS_DDS_INDEX_TO_PHASE_U32_H
#define PHASELIS_DDS_INDEX_TO_PHASE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Map index in [0,count) to the start phase of its equal-width bin in Q0.32:
 * floor(index*2^32/count). Invalid inputs leave *phase unchanged. */
bool phaselis_dds_index_to_phase_u32(uint32_t index, uint32_t count,
                               uint32_t *phase_q0_32);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_DDS_INDEX_TO_PHASE_U32_H */
