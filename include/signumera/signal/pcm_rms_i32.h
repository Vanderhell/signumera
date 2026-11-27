#ifndef SIGNUMERA_SIGNAL_PCM_RMS_I32_H
#define SIGNUMERA_SIGNAL_PCM_RMS_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Rounded RMS of a nonempty signed int32 PCM block; nearest, ties-to-even. */
bool signumera_pcm_rms_i32(const int32_t *samples, uint32_t count, uint32_t *rms);

#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_PCM_RMS_I32_H */
