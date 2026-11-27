# Contributing

Keep changes focused on correctness, portability, numerical contracts and
documentation accuracy. Preserve C99 compatibility and existing behavior
unless an independently reproducible defect justifies a change.

Before submitting, run the CTest suite in Debug and Release with strict
warnings enabled. Arithmetic changes should add deterministic edge cases and
an independent reference or invariant. Do not use the function under test as
its own oracle, and keep test checks active with `NDEBUG`.

Production code must not require heap allocation, operating-system services,
threads or external libraries. Keep build options and compiler flags scoped
to Signumera targets. Record the target and measurement method for hardware
or performance evidence.
