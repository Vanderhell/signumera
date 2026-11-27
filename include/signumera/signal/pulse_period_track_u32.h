#ifndef SIGNUMERA_SIGNAL_PULSE_PERIOD_TRACK_U32_H
#define SIGNUMERA_SIGNAL_PULSE_PERIOD_TRACK_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { uint32_t last_edge; uint8_t initialized; } signumera_pulse_period_state;
/* Call once per captured edge; usable periods are in [1, INT32_MAX]. */
bool signumera_pulse_period_track_u32(signumera_pulse_period_state *state, uint32_t timestamp,
                              uint32_t *period, bool *ready);


#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_PULSE_PERIOD_TRACK_U32_H */
