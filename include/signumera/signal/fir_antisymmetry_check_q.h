#ifndef SIGNUMERA_SIGNAL_FIR_ANTISYMMETRY_CHECK_Q_H
#define SIGNUMERA_SIGNAL_FIR_ANTISYMMETRY_CHECK_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Check exact odd symmetry of nonempty same-scale FIR taps. The status
 * return reports valid arguments; *antisymmetric reports the predicate. */
bool signumera_fir_antisymmetry_check_q(const int32_t *coefficients, uint32_t count,
                                 bool *antisymmetric);

#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_FIR_ANTISYMMETRY_CHECK_Q_H */
