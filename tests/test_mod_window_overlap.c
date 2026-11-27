#include <stdint.h>
#include <signumera/signal/mod_window_overlap_u32.h>
int main(void){ if(!signumera_mod_window_overlap_u32(1,5,5,9)||signumera_mod_window_overlap_u32(1,4,5,9))return 1; if(!signumera_mod_window_overlap_u32(UINT32_MAX-1,2,1,4)||signumera_mod_window_overlap_u32(10,20,30,40))return 2; if(!signumera_mod_window_overlap_u32(7,7,7,7)||signumera_mod_window_overlap_u32(7,7,8,8))return 3; return 0; }
