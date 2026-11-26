#ifndef PHASELIS_CPX_Q_H
#define PHASELIS_CPX_Q_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Same-scale signed fixed-point complex value. */
typedef struct {
    int32_t real;
    int32_t imag;
} phaselis_cpx_q;

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_CPX_Q_H */
