#ifndef PHASELIS_BEZIER_TANGENT3_Q_H
#define PHASELIS_BEZIER_TANGENT3_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool phaselis_bezier_tangent3_q(int16_t p0,int16_t p1,int16_t p2,int16_t p3,uint32_t t,int32_t*out);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_BEZIER_TANGENT3_Q_H */
