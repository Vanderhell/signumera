#ifndef SIGNUMERA_SIGNAL_IIR_STABILITY2_CHECK_Q_H
#define SIGNUMERA_SIGNAL_IIR_STABILITY2_CHECK_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Checks strict pole stability of z^2 + a1*z + a2, with a1/a2 in QF. */
bool signumera_iir_stability2_check_q(int32_t a1_q, int32_t a2_q,
                               unsigned fractional_bits, bool *stable);

#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_IIR_STABILITY2_CHECK_Q_H */
