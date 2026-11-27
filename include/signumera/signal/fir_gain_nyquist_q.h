#ifndef SIGNUMERA_SIGNAL_FIR_GAIN_NYQUIST_Q_H
#define SIGNUMERA_SIGNAL_FIR_GAIN_NYQUIST_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Return signed FIR response H(-1)=sum((-1)^k * coefficients[k]) in
 * int64, using causal h[0]-first tap order and preserving coefficient Q.
 * Null/empty input fails without modifying *response_q. */
bool signumera_fir_gain_nyquist_q(const int32_t *coefficients, uint32_t count,
                           int64_t *response_q);

#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_FIR_GAIN_NYQUIST_Q_H */
