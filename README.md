# Signumera

![CI](https://github.com/Vanderhell/signumera/actions/workflows/ci.yml/badge.svg) ![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg) ![Language](https://img.shields.io/badge/language-C99-informational.svg)

![Signumera banner](docs/banner.svg)

Signumera is a portable C99 library of deterministic signal, pulse and fixed-point measurement operations for embedded firmware. Its 20 standalone functions cover FIR coefficient analysis, second-order IIR checks, PCM measurements, modular time windows and phase/cycle tracking.

## Functional groups

- **FIR analysis:** coefficient absolute sum, DC and Nyquist gain, tap energy, symmetry and antisymmetry checks.
- **IIR biquad analysis:** coefficient normalization, DC response and second-order stability.
- **Sample measurements:** signed PCM peak and rounded RMS.
- **Pulse and phase timing:** edge duty/frequency, modular interval overlap, pulse-period tracking and Q0.32 cycle counting.
- **Fixed-point ratios:** signed division and unsigned ratio conversion with nearest-even rounding.

## Engineering properties

- Strict C99 production source with fixed-width integer and fixed-point APIs.
- Deterministic calculations with explicit caller-owned buffers and state.
- No required heap allocation, operating-system services, threads or third-party libraries.
- One implementation translation unit per public function for selective linking.

## Quick start

```c
#include <signumera/signal/edge_duty_q.h>
#include <stdint.h>

int main(void)
{
    uint32_t duty_q16 = 0u;
    if (!signumera_edge_duty_q(250u, 1000u, &duty_q16)) {
        return 1;
    }
    return duty_q16 == 16384u ? 0 : 1; /* Q16 representation of 0.25 */
}
```

## Build and test

```sh
cmake -S . -B build -DSIGNUMERA_BUILD_TESTS=ON -DSIGNUMERA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure -C Release
```

Tests and examples are disabled by default when included as a dependency. The project requires only a C compiler unless its optional C++ public-header smoke test is enabled.

## Integration

Installed CMake package:

```cmake
find_package(Signumera CONFIG REQUIRED)
target_link_libraries(firmware PRIVATE Signumera::Signumera)
```

`add_subdirectory()` is also supported. For direct source integration, include `<signumera/signal/edge_duty_q.h>` and compile `src/signumera_edge_duty_q.c` with the application. Other operations use the matching header and source unit; inspect the API reference for any supporting dependencies.

## Validation

All 20 functions have direct enabled host tests. The deterministic differential suite runs 100,000 fixed-seed cases across the public operations. Exact compiler, sanitizer, hardware and measurement status is recorded in [TESTING.md](docs/TESTING.md), [AUDIT.md](docs/AUDIT.md) and [PERFORMANCE.md](docs/PERFORMANCE.md). Historical ESP32-S3 measurements are clearly separated from current-revision verification.

## Documentation

| Need | Read |
|---|---|
| Choose an operation | [Family guide](docs/FAMILY_GUIDE.md) |
| Review every contract | [API reference](docs/API_REFERENCE.md) |
| Reproduce validation | [Testing](docs/TESTING.md) |
| Review design | [Architecture](docs/ARCHITECTURE.md) |
| Review embedded measurements | [Performance](docs/PERFORMANCE.md) |

## License

Apache License 2.0, copyright Vanderhell. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
