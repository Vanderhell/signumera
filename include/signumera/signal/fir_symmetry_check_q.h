#ifndef SIGNUMERA_SIGNAL_FIR_SYMMETRY_CHECK_Q_H
#define SIGNUMERA_SIGNAL_FIR_SYMMETRY_CHECK_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Check exact mirror symmetry of nonempty same-scale FIR taps. The status
 * return reports valid arguments; *symmetric reports the comparison result. */
bool signumera_fir_symmetry_check_q(const int32_t *coefficients, uint32_t count,
                             bool *symmetric);

#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_FIR_SYMMETRY_CHECK_Q_H */
