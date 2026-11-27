#ifndef SIGNUMERA_SIGNAL_IIR_BIQUAD_NORMALIZE_Q_H
#define SIGNUMERA_SIGNAL_IIR_BIQUAD_NORMALIZE_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



typedef struct {
    int32_t b0_q;
    int32_t b1_q;
    int32_t b2_q;
    int32_t a1_q;
    int32_t a2_q;
} signumera_iir_biquad_normalized_q;

/* Divide every biquad coefficient by nonzero a0 in common QF, ties-even.
 * a0 is implicit unity in the output; failure leaves *normalized unchanged. */
bool signumera_iir_biquad_normalize_q(int32_t b0_q, int32_t b1_q, int32_t b2_q,
                               int32_t a0_q, int32_t a1_q, int32_t a2_q,
                               unsigned fractional_bits,
                               signumera_iir_biquad_normalized_q *normalized);

#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_IIR_BIQUAD_NORMALIZE_Q_H */
