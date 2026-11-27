#ifndef SIGNUMERA_SIGNAL_FIR_ABS_SUM_COEFF_Q_H
#define SIGNUMERA_SIGNAL_FIR_ABS_SUM_COEFF_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Exact sum(abs(coefficients[i])) for same-scale FIR tap codes. Null or
 * empty input fails without modifying *sum_abs_q. */
bool signumera_fir_abs_sum_coeff_q(const int32_t *coefficients, uint32_t count,
                            uint64_t *sum_abs_q);

#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_FIR_ABS_SUM_COEFF_Q_H */
