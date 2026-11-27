# Testing and validation

## Coverage

Every one of the 20 public functions has a direct call in an enabled test.
The suite contains 19 behavior programs, 20 independent C public-header
builds and one C++ aggregate-header/link smoke test: 40 CTest entries.
Release test targets explicitly undefine `NDEBUG`, so existing assertion-based
checks remain active.

`test_differential.c` runs 100,000 deterministic seeded iterations through
the API set and compares results with separately expressed mathematical
references, including long-double calculations, direct FIR formulas,
polynomial stability conditions and modular-interval models. Focused tests
cover invalid inputs, edge values, state behavior and output preservation.
Finite random sampling is not an exhaustive proof over all inputs.

## Reproduce

```sh
cmake -S . -B build -DSIGNUMERA_BUILD_TESTS=ON -DSIGNUMERA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure

cmake -S . -B build-release -DSIGNUMERA_BUILD_TESTS=ON -DSIGNUMERA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --parallel
ctest --test-dir build-release --output-on-failure
```

The workflow runs separate GCC AddressSanitizer and UndefinedBehaviorSanitizer
jobs on Linux. For a local supported GCC or Clang environment:

```sh
cmake -S . -B build-asan -DSIGNUMERA_BUILD_TESTS=ON -DSIGNUMERA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_FLAGS="-fsanitize=address -fno-omit-frame-pointer" -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address"
cmake --build build-asan --parallel
ctest --test-dir build-asan --output-on-failure
```

Change `address` to `undefined` for UBSan.

## Current local host results

Executed on 2026-11-28 against the namespaced CMake tree:

| Compiler/configuration | Result |
|---|---|
| GCC 16.1.0 MinGW UCRT Debug, strict warnings | PASS, 40/40 |
| GCC 16.1.0 MinGW UCRT Release, strict warnings | PASS, 40/40 |
| MSVC 19.42.34444 Debug, strict warnings | PASS, 40/40 |
| MSVC 19.42.34444 Release, strict warnings | PASS, 40/40 |
| ClangCL 19.1.5 Debug, strict warnings | PASS, 40/40 |
| ClangCL 19.1.5 Release, strict warnings | PASS, 40/40 |
| Linux Clang | NOT RUN locally; enabled in GitHub Actions |
| ASan / UBSan | NOT RUN locally on Windows; current-commit remote results pending |

An earlier hosted workflow passed all eight jobs for the pre-productization
revision. The updated workflow must be checked on the current commit before
reporting remote CI status.

## ESP32-S3 evidence

Historical evidence: the pre-namespace implementation was tested on an
ESP32-S3 using Arduino ESP32 core 3.3.10. Its validation firmware exercised
all 20 functions and emitted `SIGNUMERA_HW_PASS`. The current migration only
renamed public symbols, headers and file paths; a normalized comparison found
the 20 implementation bodies unchanged. This is historical device evidence,
not a newly executed current-revision firmware run.

The same historical validation includes five repeated timing runs per API at
240 MHz with `-Os`, plus linker-map and RAM observations. Values and limits
are in [PERFORMANCE.md](PERFORMANCE.md). No current-revision target run has
been performed.
