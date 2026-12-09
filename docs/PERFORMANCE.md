# Performance

## ESP32-S3 validation run (2026-12-08)

The ESP32-S3 validation firmware executed all 19 enabled Signumera test programs successfully at 240 MHz, built with ESP-IDF 5.5.1, Xtensa GCC 14.2.0, and `-O3`.

API cycle observations and linked production-source flash/static RAM contributions are reported in the profile section below. Stack usage was not measured. The complete validation firmware binary was 193,200 bytes, including ESP-IDF runtime and test harness.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **2672 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `20` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `signumera_edge_duty_q` | 100006 | 226 | 39 | 1651 |
| `signumera_edge_frequency_q` | 100004 | 232 | 43 | 1655 |
| `signumera_fir_abs_sum_coeff_q` | 100006 | 96 | 41 | 1497 |
| `signumera_fir_antisymmetry_check_q` | 100009 | 64 | 45 | 1540 |
| `signumera_fir_gain_dc_q` | 100004 | 100 | 42 | 1513 |
| `signumera_fir_gain_nyquist_q` | 100007 | 128 | 43 | 1516 |
| `signumera_fir_symmetry_check_q` | 100007 | 57 | 45 | 1494 |
| `signumera_fir_tap_energy_q` | 100006 | 150 | 46 | 1609 |
| `signumera_frequency_bin_from_hz_u32` | 100006 | 170 | 42 | 1801 |
| `signumera_iir_biquad_dc_q` | 100008 | 891 | 46 | 5357 |
| `signumera_iir_biquad_normalize_q` | 100005 | 2222 | 46 | 6083 |
| `signumera_iir_stability2_check_q` | 100005 | 77 | 42 | 1482 |
| `signumera_mod_interval_contains_u32` | 299827 | 36 | 36 | 1478 |
| `signumera_mod_window_overlap_u32` | 100006 | 446 | 240 | 2366 |
| `signumera_pcm_peak_i32` | 100004 | 68 | 44 | 1493 |
| `signumera_pcm_rms_i32` | 200007 | 3219 | 43 | 6975 |
| `signumera_pulse_period_track_u32` | 100004 | 62 | 49 | 1450 |
| `signumera_q_div_round_even` | 600016 | 265 | 46 | 2300 |
| `signumera_ratio_round_even_u32` | 149990 | 57 | 38 | 1457 |
| `signumera_wave_cycle_count_u32` | 1100004 | 61 | 47 | 1452 |
