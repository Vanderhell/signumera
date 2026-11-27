#ifndef SIGNUMERA_SIGNAL_EDGE_FREQUENCY_Q_H
#define SIGNUMERA_SIGNAL_EDGE_FREQUENCY_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert timer_hz/period_ticks to unsigned Q16 Hz, nearest ties to even. */
bool signumera_edge_frequency_q(uint32_t timer_hz, uint32_t period_ticks,
                         uint32_t *frequency_q16);


#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_EDGE_FREQUENCY_Q_H */
