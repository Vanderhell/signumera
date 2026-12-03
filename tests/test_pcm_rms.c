#include <signumera/signal/pcm_rms_i32.h>

#include <limits.h>
#include <stdint.h>
#include <stddef.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint64_t reference_rms(const int32_t *samples, uint32_t count)
{
    uint64_t sum = 0u;
    uint64_t mean, lo = 0u, hi = UINT64_C(2147483649), root, base, excess, threshold;
    uint32_t i;
    for (i = 0u; i < count; ++i) {
        int64_t value = samples[i];
        uint64_t magnitude = (uint64_t)(value < 0 ? -value : value);
        sum += magnitude * magnitude;
    }
    mean = sum / count;
    while (lo + 1u < hi) {
        uint64_t mid = lo + (hi - lo) / 2u;
        if (mid <= UINT32_MAX && mid * mid <= mean) lo = mid;
        else hi = mid;
    }
    root = lo;
    base = root * root * count;
    excess = sum - base;
    threshold = root * count;
    if (excess > threshold) {
        excess -= threshold;
        /* Compare against root+1/2 without multiplying the large sum by four. */
        if (excess * 4u > count ||
            (excess * 4u == count && (root & 1u) != 0u)) {
            ++root;
        }
    }
    return root;
}

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static int32_t bounded_sample(uint32_t *state)
{
    int32_t value = (int32_t)(next_u32(state) % 200000001u);
    return value - 100000000;
}

int main(void)
{
    int32_t samples[16];
    uint32_t rms = 99u, seed = UINT32_C(0x1562f00d);
    unsigned i, j;

    samples[0] = 3; samples[1] = 4;
    CHECK(signumera_pcm_rms_i32(samples, 2u, &rms) && rms == 4u);
    samples[0] = INT32_MIN;
    CHECK(signumera_pcm_rms_i32(samples, 1u, &rms) && rms == UINT32_C(2147483648));
    samples[0] = INT32_MAX;
    CHECK(signumera_pcm_rms_i32(samples, 1u, &rms) && rms == (uint32_t)INT32_MAX);
    samples[0] = INT32_MIN; samples[1] = INT32_MAX;
    CHECK(signumera_pcm_rms_i32(samples, 2u, &rms) && rms == UINT32_C(2147483648));

    rms = 99u;
    CHECK(!signumera_pcm_rms_i32(samples, 0u, &rms) && rms == 99u);
    CHECK(!signumera_pcm_rms_i32(0, 2u, &rms) && rms == 99u);
    CHECK(!signumera_pcm_rms_i32(samples, 2u, 0));

    for (i = 0u; i < 100000u; ++i) {
        uint32_t count = (next_u32(&seed) % 16u) + 1u;
        uint64_t expected;
        for (j = 0u; j < count; ++j) samples[j] = bounded_sample(&seed);
        expected = reference_rms(samples, count);
        CHECK(signumera_pcm_rms_i32(samples, count, &rms));
        CHECK(rms == expected);
        CHECK(rms <= UINT32_C(100000000));
    }
    return 0;
}
