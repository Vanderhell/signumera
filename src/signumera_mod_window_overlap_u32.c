#include <signumera/signal/mod_window_overlap_u32.h>
#include <signumera/signal/mod_interval_contains_u32.h>

bool signumera_mod_window_overlap_u32(uint32_t a_start, uint32_t a_end,
                               uint32_t b_start, uint32_t b_end)
{
    return signumera_mod_interval_contains_u32(a_start, a_end, b_start) ||
           signumera_mod_interval_contains_u32(a_start, a_end, b_end) ||
           signumera_mod_interval_contains_u32(b_start, b_end, a_start) ||
           signumera_mod_interval_contains_u32(b_start, b_end, a_end);
}