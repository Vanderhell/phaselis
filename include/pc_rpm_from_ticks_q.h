#ifndef RM_RPM_FROM_TICKS_Q_H
#define RM_RPM_FROM_TICKS_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Q16 RPM from period between encoder pulses: timer_hz, period_ticks,
 * counts_per_revolution. Nearest-even; false on zero period/CPR, null output,
 * or result outside uint32 Q16 range. Failure preserves *rpm_q16. */
bool pc_rpm_from_ticks_q(uint32_t timer_hz, uint32_t period_ticks,
                         uint32_t counts_per_revolution, uint32_t *rpm_q16);
#endif
