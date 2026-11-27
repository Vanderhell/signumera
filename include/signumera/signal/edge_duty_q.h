#ifndef SIGNUMERA_SIGNAL_EDGE_DUTY_Q_H
#define SIGNUMERA_SIGNAL_EDGE_DUTY_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert high_ticks/period_ticks to Q16 duty in [0,65536], nearest-even. */
bool signumera_edge_duty_q(uint32_t high_ticks, uint32_t period_ticks,
                    uint32_t *duty_q16);


#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_EDGE_DUTY_Q_H */
