# Performance and footprint

## Historical ESP32-S3 measurements

The measurements below are from the pre-namespace implementation on an
ESP32-S3 revision v0.2 with Arduino ESP32 core 3.3.10 at 240 MHz. The benchmark
compiled the library C units with `-Os`. Each case ran 20,000 iterations in
five repeats; the table reports median integer cycles per call. Timing includes
the direct call loop and result-use overhead. These are comparative samples,
not isolated instruction costs or worst-case execution-time guarantees.

| Operation | Median cycles/call | Approx. time at 240 MHz |
|---|---:|---:|
| `signumera_edge_duty_q` | 212 | 0.88 µs |
| `signumera_edge_frequency_q` | 216 | 0.90 µs |
| `signumera_fir_abs_sum_coeff_q` (5 taps) | 95 | 0.40 µs |
| `signumera_fir_antisymmetry_check_q` (5 taps) | 53 | 0.22 µs |
| `signumera_fir_gain_dc_q` (5 taps) | 100 | 0.42 µs |
| `signumera_fir_gain_nyquist_q` (5 taps) | 130 | 0.54 µs |
| `signumera_fir_symmetry_check_q` (5 taps) | 69 | 0.29 µs |
| `signumera_fir_tap_energy_q` (5 taps) | 150 | 0.63 µs |
| `signumera_frequency_bin_from_hz_u32` | 86 | 0.36 µs |
| `signumera_iir_biquad_dc_q` | 313 | 1.30 µs |
| `signumera_iir_biquad_normalize_q` | 1,390 | 5.79 µs |
| `signumera_iir_stability2_check_q` | 83 | 0.35 µs |
| `signumera_mod_interval_contains_u32` | 26 | 0.11 µs |
| `signumera_mod_window_overlap_u32` | 35 | 0.15 µs |
| `signumera_pcm_peak_i32` (5 samples) | 77 | 0.32 µs |
| `signumera_pcm_rms_i32` (5 samples) | 4,155 | 17.31 µs |
| `signumera_pulse_period_track_u32` | 51 | 0.21 µs |
| `signumera_q_div_round_even` | 280 | 1.17 µs |
| `signumera_ratio_round_even_u32` | 43 | 0.18 µs |
| `signumera_wave_cycle_count_u32` | 49 | 0.20 µs |

These figures were collected before API namespacing. The implementation bodies
were preserved by the migration; a normalized comparison found no algorithm
changes. The current revision has not been separately benchmarked on device.

## Flash and RAM

From the same historical firmware/linker-map build:

- All 20 Signumera operations contributed **2,565 bytes** of linked text and
  literals in the recorded configuration.
- Signumera object files contributed **0 bytes** of `.data` and `.bss`.
- The complete Arduino firmware used **316,112 bytes** of program storage
  (24% of its 1,310,720-byte application limit).
- The complete firmware reported **22,192 bytes** of global/static RAM
  (6% of 327,680 bytes), leaving 305,488 bytes.
- A FreeRTOS task stack watermark reported **7,068 bytes free** before and
  after a no-serial probe invoking all APIs. This single whole-task observation
  is not a per-function or maximum stack bound.

Firmware totals include the Arduino core, USB serial, benchmark harness and
all linked code; they must not be attributed to the library. The current
revision's isolated flash, static RAM and stack usage are **NOT MEASURED**.
Re-measure for the intended compiler, optimization, workload and target before
using these historical values for a deployment decision.
