#ifndef SIGNUMERA_SIGNAL_PCM_PEAK_I32_H
#define SIGNUMERA_SIGNAL_PCM_PEAK_I32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Return maximum absolute signed PCM sample over a nonempty block.
 * INT32_MIN has magnitude 2^31 and is represented by uint32_t.
 * Null/empty input returns false and preserves *peak. */
bool signumera_pcm_peak_i32(const int32_t *samples, size_t count, uint32_t *peak);

#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_PCM_PEAK_I32_H */
