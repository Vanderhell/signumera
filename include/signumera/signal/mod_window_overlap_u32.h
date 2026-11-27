#ifndef SIGNUMERA_SIGNAL_MOD_WINDOW_OVERLAP_U32_H
#define SIGNUMERA_SIGNAL_MOD_WINDOW_OVERLAP_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Overlap of two closed forward arcs on the uint32_t ring. */
bool signumera_mod_window_overlap_u32(uint32_t a_start, uint32_t a_end,
                               uint32_t b_start, uint32_t b_end);


#ifdef __cplusplus
}
#endif

#endif /* SIGNUMERA_SIGNAL_MOD_WINDOW_OVERLAP_U32_H */
