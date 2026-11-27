# Audit register

## Public API inventory and direct tests

The current public surface has 20 callable C99 functions in 20 self-contained
headers and 20 separate implementation units. Each callable function is
directly invoked by at least one enabled behavior test. The test mapping and
declared signatures are listed in [API_REFERENCE.md](API_REFERENCE.md).

## Review findings

- `OK`: production implementations were reviewed for bounds, integer
  promotions, signed/unsigned conversion, shifts, division by zero, rounding,
  output preservation and deterministic state handling. No production
  algorithm defect was confirmed in this audit.
- `BUG (test-only, fixed)`: an earlier Release test used `assert()` while
  `NDEBUG` disabled its checks. Release test targets now undefine `NDEBUG`,
  and the affected check uses an explicit test condition.
- `BUG (test-only, fixed)`: an earlier composition test exercised unrelated
  helper logic. It was replaced by direct edge-duty and edge-frequency checks.
- `BUG (test portability, fixed)`: the hosted Linux build exposed missing
  `<stddef.h>` includes in two test sources. The includes were added and the
  hosted workflow passed on the earlier revision.
- `RISK`: deterministic differential sampling is not exhaustive across the
  complete input domains. Floating-point references also have finite
  precision. No global approximation bound is claimed beyond exact integer
  contracts.

No production algorithm was changed during API namespacing or CMake
productization. A normalized text comparison against the pre-migration source
confirmed all 20 implementation bodies were otherwise identical.

## Current host validation

Executed on 2026-11-28 after namespace and build-system migration:

| Toolchain/configuration | Result |
|---|---|
| GCC 16.1.0 MinGW UCRT Debug | PASS, 40/40 CTest |
| GCC 16.1.0 MinGW UCRT Release | PASS, 40/40 CTest |
| MSVC 19.42.34444 Debug | PASS, 40/40 CTest |
| MSVC 19.42.34444 Release | PASS, 40/40 CTest |
| ClangCL 19.1.5 Debug | PASS, 40/40 CTest |
| ClangCL 19.1.5 Release | PASS, 40/40 CTest |
| GCC/Clang Linux ASan and UBSan for this revision | Pending remote CI |

Each matrix configuration compiles the production library, runs 19 behavior
test programs, compiles all 20 public headers independently as C, and builds
and runs one C++ aggregate-header/link smoke test.

## Hardware evidence and limits

A historical ESP32-S3 firmware run on the pre-namespace implementation called
all 20 APIs and emitted `SIGNUMERA_HW_PASS`. The current migration changed
names and file paths; the implementation bodies match after that systematic
renaming. This report is historical evidence and not a new current-revision
hardware execution. Historical performance and memory data are in
[PERFORMANCE.md](PERFORMANCE.md).

Current-revision device execution is **NOT VERIFIED**. Randomized tests are
not exhaustive correctness proofs. A sampled task stack watermark does not
establish a per-function or worst-case stack bound.
