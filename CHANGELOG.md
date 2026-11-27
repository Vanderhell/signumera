# Changelog

## 0.2.0

- Product API namespace and public header paths now use `signumera_` and
  `signumera/signal/` consistently. This is a source-breaking change from
  0.1.0; update include paths and callable/type names when migrating.
- Added an exported CMake package target, install rules, opt-in tests/examples,
  standalone header checks, an integration example and a GCC/Clang/MSVC CI
  matrix with AddressSanitizer and UndefinedBehaviorSanitizer jobs.
- No production algorithm changed as part of this migration.
