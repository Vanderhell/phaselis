#ifndef PHASELIS_Q_DIV_ROUND_EVEN_H
#define PHASELIS_Q_DIV_ROUND_EVEN_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Compute (a * 2^fractional_bits) / b to int32 using nearest-even rounding.
 * fractional_bits is in [0,31], b must be nonzero, and failure preserves
 * *quotient. */
bool phaselis_q_div_round_even(int32_t a, int32_t b,
                               unsigned fractional_bits, int32_t *quotient);

#ifdef __cplusplus
}
#endif

#endif /* PHASELIS_Q_DIV_ROUND_EVEN_H */
