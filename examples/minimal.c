#include <signumera/signal/edge_duty_q.h>

#include <stdint.h>

int main(void)
{
    uint32_t duty_q16 = 0u;

    if (!signumera_edge_duty_q(250u, 1000u, &duty_q16)) {
        return 1;
    }
    return duty_q16 == 16384u ? 0 : 1;
}
