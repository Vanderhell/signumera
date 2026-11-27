#include <stdint.h>
#include <signumera/signal/frequency_bin_from_hz_u32.h>
int main(void){ uint32_t b=77; if(!signumera_frequency_bin_from_hz_u32(1,8,8,&b)||b!=1)return 1; if(!signumera_frequency_bin_from_hz_u32(7,8,8,&b)||b!=7)return 2; if(!signumera_frequency_bin_from_hz_u32(1,2,1,&b)||b!=0)return 3; if(!signumera_frequency_bin_from_hz_u32(UINT32_MAX-1u,UINT32_MAX,UINT32_MAX,&b)||b!=UINT32_MAX-1u)return 4; b=99; if(signumera_frequency_bin_from_hz_u32(8,8,8,&b)||b!=99)return 5; if(signumera_frequency_bin_from_hz_u32(0,1,1,0))return 6; return 0; }
