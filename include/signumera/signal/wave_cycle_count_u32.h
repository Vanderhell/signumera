#ifndef SIGNUMERA_SIGNAL_WAVE_CYCLE_COUNT_U32_H
#define SIGNUMERA_SIGNAL_WAVE_CYCLE_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Advance Q0.32 phase by increment and count a wrap as one completed cycle.
 * If the cycle count would overflow, return false without changing either
 * state. Phase and cycle counter objects must be distinct/non-overlapping.
 */
bool signumera_wave_cycle_count_u32(uint32_t *phase_q0_32,
                             uint32_t increment_q0_32,
                             uint32_t *completed_cycles);


#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_WAVE_CYCLE_COUNT_U32_H */
