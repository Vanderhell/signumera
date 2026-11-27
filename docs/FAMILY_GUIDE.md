# API family guide

Signumera is split into three functional groups. Use the [API reference](API_REFERENCE.md) for every public operation and its automated test target.

- **Edge and timing:** `signumera_edge_duty_q`, `signumera_edge_frequency_q`, `signumera_frequency_bin_from_hz_u32`, `signumera_pulse_period_track_u32`, `signumera_wave_cycle_count_u32`.
- **FIR and IIR analysis:** `signumera_fir_abs_sum_coeff_q`, `signumera_fir_antisymmetry_check_q`, `signumera_fir_gain_dc_q`, `signumera_fir_gain_nyquist_q`, `signumera_fir_symmetry_check_q`, `signumera_fir_tap_energy_q`, `signumera_iir_biquad_dc_q`, `signumera_iir_biquad_normalize_q`, `signumera_iir_stability2_check_q`.
- **PCM, ratios and modular intervals:** `signumera_mod_interval_contains_u32`, `signumera_mod_window_overlap_u32`, `signumera_pcm_peak_i32`, `signumera_pcm_rms_i32`, `signumera_q_div_round_even`, `signumera_ratio_round_even_u32`.

Each API is a standalone C99 function with caller-owned buffers and state. The library requires no operating-system service or dynamic allocation.

See [testing](TESTING.md) and the [audit register](AUDIT.md) for validation coverage and limits.
