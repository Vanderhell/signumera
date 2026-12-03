# Signumera API reference

The 20 public callable functions are indexed below. Each item links its self-contained header, C99 declaration, concise contract text from the header and direct enabled test sources. The header is authoritative for complete input, output and failure rules.

## API index

| Function | Declared behavior | Header | Direct test |
|---|---|---|---|
| [`signumera_edge_duty_q`](#signumera_edge_duty_q) | Convert high_ticks/period_ticks to Q16 duty in [0,65536], nearest-even. | [`edge_duty_q.h`](../include/signumera/signal/edge_duty_q.h) | [`test_composition.c`](../tests/test_composition.c), [`test_differential.c`](../tests/test_differential.c) |
| [`signumera_edge_frequency_q`](#signumera_edge_frequency_q) | Convert timer_hz/period_ticks to unsigned Q16 Hz, nearest ties to even. | [`edge_frequency_q.h`](../include/signumera/signal/edge_frequency_q.h) | [`test_composition.c`](../tests/test_composition.c), [`test_differential.c`](../tests/test_differential.c) |
| [`signumera_fir_abs_sum_coeff_q`](#signumera_fir_abs_sum_coeff_q) | Exact sum(abs(coefficients[i])) for same-scale FIR tap codes. Null or empty input fails without modifying *sum_abs_q. | [`fir_abs_sum_coeff_q.h`](../include/signumera/signal/fir_abs_sum_coeff_q.h) | [`test_abs_sum.c`](../tests/test_abs_sum.c), [`test_differential.c`](../tests/test_differential.c) |
| [`signumera_fir_antisymmetry_check_q`](#signumera_fir_antisymmetry_check_q) | Check exact odd symmetry of nonempty same-scale FIR taps. The status return reports valid arguments; *antisymmetric reports the predicate. | [`fir_antisymmetry_check_q.h`](../include/signumera/signal/fir_antisymmetry_check_q.h) | [`test_antisymmetry.c`](../tests/test_antisymmetry.c), [`test_differential.c`](../tests/test_differential.c) |
| [`signumera_fir_gain_dc_q`](#signumera_fir_gain_dc_q) | Return the exact FIR DC-gain numerator, sum(coefficients), in signed int64. Coefficients share an implicit Q scale; output keeps that scale. Null/empty input fails without modifying *gain_q. | [`fir_gain_dc_q.h`](../include/signumera/signal/fir_gain_dc_q.h) | [`test_differential.c`](../tests/test_differential.c), [`test_gain.c`](../tests/test_gain.c) |
| [`signumera_fir_gain_nyquist_q`](#signumera_fir_gain_nyquist_q) | Return signed FIR response H(-1)=sum((-1)^k * coefficients[k]) in int64, using causal h[0]-first tap order and preserving coefficient Q. Null/empty input fails without modifying *response_q. | [`fir_gain_nyquist_q.h`](../include/signumera/signal/fir_gain_nyquist_q.h) | [`test_differential.c`](../tests/test_differential.c), [`test_gain.c`](../tests/test_gain.c) |
| [`signumera_fir_symmetry_check_q`](#signumera_fir_symmetry_check_q) | Check exact mirror symmetry of nonempty same-scale FIR taps. The status return reports valid arguments; *symmetric reports the comparison result. | [`fir_symmetry_check_q.h`](../include/signumera/signal/fir_symmetry_check_q.h) | [`test_differential.c`](../tests/test_differential.c), [`test_fir_symmetry.c`](../tests/test_fir_symmetry.c) |
| [`signumera_fir_tap_energy_q`](#signumera_fir_tap_energy_q) | Exact sum of tap-code squares (Q(2F) for QF taps). Null, empty, or uint64-overflowing input fails without modifying *energy_q2. | [`fir_tap_energy_q.h`](../include/signumera/signal/fir_tap_energy_q.h) | [`test_differential.c`](../tests/test_differential.c), [`test_fir_energy.c`](../tests/test_fir_energy.c) |
| [`signumera_frequency_bin_from_hz_u32`](#signumera_frequency_bin_from_hz_u32) | Map integer-Hz frequency to the nearest-even bin of a full complex DFT. Requires sample_rate_hz > 0, transform_length > 0 and frequency_hz < sample_rate_hz. A rounded bin equal to transform_length wraps to zero. Invalid input leaves bin unchanged. | [`frequency_bin_from_hz_u32.h`](../include/signumera/signal/frequency_bin_from_hz_u32.h) | [`test_differential.c`](../tests/test_differential.c), [`test_frequency_bin.c`](../tests/test_frequency_bin.c) |
| [`signumera_iir_biquad_dc_q`](#signumera_iir_biquad_dc_q) | Compute exact normalized-frequency DC gain from six common-Q biquad coefficients. Requires nonzero a0 and a0+a1+a2; failure preserves output. | [`iir_biquad_dc_q.h`](../include/signumera/signal/iir_biquad_dc_q.h) | [`test_differential.c`](../tests/test_differential.c), [`test_iir_biquad_dc.c`](../tests/test_iir_biquad_dc.c) |
| [`signumera_iir_biquad_normalize_q`](#signumera_iir_biquad_normalize_q) | Divide every biquad coefficient by nonzero a0 in common QF, ties-even. a0 is implicit unity in the output; failure leaves *normalized unchanged. | [`iir_biquad_normalize_q.h`](../include/signumera/signal/iir_biquad_normalize_q.h) | [`test_differential.c`](../tests/test_differential.c), [`test_iir_normalize.c`](../tests/test_iir_normalize.c) |
| [`signumera_iir_stability2_check_q`](#signumera_iir_stability2_check_q) | Checks strict pole stability of z^2 + a1*z + a2, with a1/a2 in QF. | [`iir_stability2_check_q.h`](../include/signumera/signal/iir_stability2_check_q.h) | [`test_differential.c`](../tests/test_differential.c), [`test_iir_stability.c`](../tests/test_iir_stability.c) |
| [`signumera_mod_interval_contains_u32`](#signumera_mod_interval_contains_u32) | Closed forward arc on the uint32_t ring; equal endpoints denote one point. | [`mod_interval_contains_u32.h`](../include/signumera/signal/mod_interval_contains_u32.h) | [`test_differential.c`](../tests/test_differential.c), [`test_mod_interval.c`](../tests/test_mod_interval.c) |
| [`signumera_mod_window_overlap_u32`](#signumera_mod_window_overlap_u32) | Overlap of two closed forward arcs on the uint32_t ring. | [`mod_window_overlap_u32.h`](../include/signumera/signal/mod_window_overlap_u32.h) | [`test_differential.c`](../tests/test_differential.c), [`test_mod_window_overlap.c`](../tests/test_mod_window_overlap.c) |
| [`signumera_pcm_peak_i32`](#signumera_pcm_peak_i32) | Return maximum absolute signed PCM sample over a nonempty block. INT32_MIN has magnitude 2^31 and is represented by uint32_t. Null/empty input returns false and preserves *peak. | [`pcm_peak_i32.h`](../include/signumera/signal/pcm_peak_i32.h) | [`test_differential.c`](../tests/test_differential.c), [`test_pcm_peak.c`](../tests/test_pcm_peak.c) |
| [`signumera_pcm_rms_i32`](#signumera_pcm_rms_i32) | Rounded RMS of a nonempty signed int32 PCM block; nearest, ties-to-even. | [`pcm_rms_i32.h`](../include/signumera/signal/pcm_rms_i32.h) | [`test_differential.c`](../tests/test_differential.c), [`test_pcm_rms.c`](../tests/test_pcm_rms.c) |
| [`signumera_pulse_period_track_u32`](#signumera_pulse_period_track_u32) | Call once per captured edge; usable periods are in [1, INT32_MAX]. | [`pulse_period_track_u32.h`](../include/signumera/signal/pulse_period_track_u32.h) | [`test_differential.c`](../tests/test_differential.c), [`test_pulse_period.c`](../tests/test_pulse_period.c) |
| [`signumera_q_div_round_even`](#signumera_q_div_round_even) | Compute (a*2^f)/b to int32, nearest-even; f=0..31 and b!=0. | [`q_div_round_even.h`](../include/signumera/signal/q_div_round_even.h) | [`test_differential.c`](../tests/test_differential.c), [`test_q_div.c`](../tests/test_q_div.c) |
| [`signumera_ratio_round_even_u32`](#signumera_ratio_round_even_u32) | Round numerator/denominator to nearest integer, ties to even. | [`ratio_round_even_u32.h`](../include/signumera/signal/ratio_round_even_u32.h) | [`test_differential.c`](../tests/test_differential.c), [`test_ratio.c`](../tests/test_ratio.c) |
| [`signumera_wave_cycle_count_u32`](#signumera_wave_cycle_count_u32) | Advance Q0.32 phase by increment and count a wrap as one completed cycle. If the cycle count would overflow, return false without changing either state. Phase and cycle counter objects must be distinct/non-overlapping. | [`wave_cycle_count_u32.h`](../include/signumera/signal/wave_cycle_count_u32.h) | [`test_cycle_count.c`](../tests/test_cycle_count.c), [`test_differential.c`](../tests/test_differential.c) |

## Integration

CMake consumers may use `find_package(Signumera CONFIG REQUIRED)` and link `Signumera::Signumera`, or add this project with `add_subdirectory()`. For direct source integration, compile the operation's implementation unit listed in each API entry.

```c
#include <stdint.h>
#include <signumera/signal/edge_duty_q.h>
int main(void) { uint32_t duty=0; return signumera_edge_duty_q(250u,1000u,&duty) && duty==16384u ? 0 : 1; }
```

## Callable APIs

### signumera_edge_duty_q

Header: [`edge_duty_q.h`](../include/signumera/signal/edge_duty_q.h)

**Purpose and declared contract:** Convert high_ticks/period_ticks to Q16 duty in [0,65536], nearest-even.

**C99 declaration:**

```c
bool signumera_edge_duty_q(uint32_t high_ticks, uint32_t period_ticks,
                    uint32_t *duty_q16);
```

**Direct tests:** [`test_composition.c`](../tests/test_composition.c), [`test_differential.c`](../tests/test_differential.c)

### signumera_edge_frequency_q

Header: [`edge_frequency_q.h`](../include/signumera/signal/edge_frequency_q.h)

**Purpose and declared contract:** Convert timer_hz/period_ticks to unsigned Q16 Hz, nearest ties to even.

**C99 declaration:**

```c
bool signumera_edge_frequency_q(uint32_t timer_hz, uint32_t period_ticks,
                         uint32_t *frequency_q16);
```

**Direct tests:** [`test_composition.c`](../tests/test_composition.c), [`test_differential.c`](../tests/test_differential.c)

### signumera_fir_abs_sum_coeff_q

Header: [`fir_abs_sum_coeff_q.h`](../include/signumera/signal/fir_abs_sum_coeff_q.h)

**Purpose and declared contract:** Exact sum(abs(coefficients[i])) for same-scale FIR tap codes. Null or empty input fails without modifying *sum_abs_q.

**C99 declaration:**

```c
bool signumera_fir_abs_sum_coeff_q(const int32_t *coefficients, uint32_t count,
                            uint64_t *sum_abs_q);
```

**Direct tests:** [`test_abs_sum.c`](../tests/test_abs_sum.c), [`test_differential.c`](../tests/test_differential.c)

### signumera_fir_antisymmetry_check_q

Header: [`fir_antisymmetry_check_q.h`](../include/signumera/signal/fir_antisymmetry_check_q.h)

**Purpose and declared contract:** Check exact odd symmetry of nonempty same-scale FIR taps. The status return reports valid arguments; *antisymmetric reports the predicate.

**C99 declaration:**

```c
bool signumera_fir_antisymmetry_check_q(const int32_t *coefficients, uint32_t count,
                                 bool *antisymmetric);
```

**Direct tests:** [`test_antisymmetry.c`](../tests/test_antisymmetry.c), [`test_differential.c`](../tests/test_differential.c)

### signumera_fir_gain_dc_q

Header: [`fir_gain_dc_q.h`](../include/signumera/signal/fir_gain_dc_q.h)

**Purpose and declared contract:** Return the exact FIR DC-gain numerator, sum(coefficients), in signed int64. Coefficients share an implicit Q scale; output keeps that scale. Null/empty input fails without modifying *gain_q.

**C99 declaration:**

```c
bool signumera_fir_gain_dc_q(const int32_t *coefficients, uint32_t count,
                      int64_t *gain_q);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_gain.c`](../tests/test_gain.c). The seeded differential suite checks 100,000 iterations against an independently accumulated int64 coefficient sum; direct boundary tests include INT32_MIN/INT32_MAX, empty input, NULL and output preservation. GCC and MSVC Debug/Release targeted tests passed.

### signumera_fir_gain_nyquist_q

Header: [`fir_gain_nyquist_q.h`](../include/signumera/signal/fir_gain_nyquist_q.h)

**Purpose and declared contract:** Return signed FIR response H(-1)=sum((-1)^k * coefficients[k]) in int64, using causal h[0]-first tap order and preserving coefficient Q. Null/empty input fails without modifying *response_q.

**C99 declaration:**

```c
bool signumera_fir_gain_nyquist_q(const int32_t *coefficients, uint32_t count,
                           int64_t *response_q);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_gain.c`](../tests/test_gain.c)

### signumera_fir_symmetry_check_q

Header: [`fir_symmetry_check_q.h`](../include/signumera/signal/fir_symmetry_check_q.h)

**Purpose and declared contract:** Check exact mirror symmetry of nonempty same-scale FIR taps. The status return reports valid arguments; *symmetric reports the comparison result.

**C99 declaration:**

```c
bool signumera_fir_symmetry_check_q(const int32_t *coefficients, uint32_t count,
                             bool *symmetric);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_fir_symmetry.c`](../tests/test_fir_symmetry.c)

### signumera_fir_tap_energy_q

Header: [`fir_tap_energy_q.h`](../include/signumera/signal/fir_tap_energy_q.h)

**Purpose and declared contract:** Exact sum of tap-code squares (Q(2F) for QF taps). Null, empty, or uint64-overflowing input fails without modifying *energy_q2.

**C99 declaration:**

```c
bool signumera_fir_tap_energy_q(const int32_t *coefficients, uint32_t count,
                         uint64_t *energy_q2);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_fir_energy.c`](../tests/test_fir_energy.c)

### signumera_frequency_bin_from_hz_u32

Header: [`frequency_bin_from_hz_u32.h`](../include/signumera/signal/frequency_bin_from_hz_u32.h)

**Purpose and declared contract:** Map integer-Hz frequency to the nearest-even bin of a full complex DFT. Requires sample_rate_hz > 0, transform_length > 0 and frequency_hz < sample_rate_hz. A rounded bin equal to transform_length wraps to zero. Invalid input leaves bin unchanged.

**C99 declaration:**

```c
bool signumera_frequency_bin_from_hz_u32(uint32_t frequency_hz, uint32_t sample_rate_hz,
                                  uint32_t transform_length, uint32_t *bin);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_frequency_bin.c`](../tests/test_frequency_bin.c)

### signumera_iir_biquad_dc_q

Header: [`iir_biquad_dc_q.h`](../include/signumera/signal/iir_biquad_dc_q.h)

**Purpose and declared contract:** Compute exact normalized-frequency DC gain from six common-Q biquad coefficients. Requires nonzero a0 and a0+a1+a2; failure preserves output.

**C99 declaration:**

```c
bool signumera_iir_biquad_dc_q(int32_t b0_q, int32_t b1_q, int32_t b2_q,
                        int32_t a0_q, int32_t a1_q, int32_t a2_q,
                        unsigned fractional_bits, int32_t *gain_q);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_iir_biquad_dc.c`](../tests/test_iir_biquad_dc.c)

### signumera_iir_biquad_normalize_q

Header: [`iir_biquad_normalize_q.h`](../include/signumera/signal/iir_biquad_normalize_q.h)

**Purpose and declared contract:** Divide every biquad coefficient by nonzero a0 in common QF, ties-even. a0 is implicit unity in the output; failure leaves *normalized unchanged.

**C99 declaration:**

```c
bool signumera_iir_biquad_normalize_q(int32_t b0_q, int32_t b1_q, int32_t b2_q,
                               int32_t a0_q, int32_t a1_q, int32_t a2_q,
                               unsigned fractional_bits,
                               signumera_iir_biquad_normalized_q *normalized);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_iir_normalize.c`](../tests/test_iir_normalize.c). The seeded suite compares five normalized coefficients against long-double nearest-even references in 100,000 iterations; direct cases cover zero denominator, invalid fractional bits, overflow and failure preservation. GCC and MSVC Debug/Release targeted tests passed.

### signumera_iir_stability2_check_q

Header: [`iir_stability2_check_q.h`](../include/signumera/signal/iir_stability2_check_q.h)

**Purpose and declared contract:** Checks strict pole stability of z^2 + a1*z + a2, with a1/a2 in QF.

**C99 declaration:**

```c
bool signumera_iir_stability2_check_q(int32_t a1_q, int32_t a2_q,
                               unsigned fractional_bits, bool *stable);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_iir_stability.c`](../tests/test_iir_stability.c)

### signumera_mod_interval_contains_u32

Header: [`mod_interval_contains_u32.h`](../include/signumera/signal/mod_interval_contains_u32.h)

**Purpose and declared contract:** Closed forward arc on the uint32_t ring; equal endpoints denote one point.

**C99 declaration:**

```c
bool signumera_mod_interval_contains_u32(uint32_t start, uint32_t end,
                                  uint32_t point);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_mod_interval.c`](../tests/test_mod_interval.c)

### signumera_mod_window_overlap_u32

Header: [`mod_window_overlap_u32.h`](../include/signumera/signal/mod_window_overlap_u32.h)

**Purpose and declared contract:** Overlap of two closed forward arcs on the uint32_t ring.

**C99 declaration:**

```c
bool signumera_mod_window_overlap_u32(uint32_t a_start, uint32_t a_end,
                               uint32_t b_start, uint32_t b_end);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_mod_window_overlap.c`](../tests/test_mod_window_overlap.c)

### signumera_pcm_peak_i32

Header: [`pcm_peak_i32.h`](../include/signumera/signal/pcm_peak_i32.h)

**Purpose and declared contract:** Return maximum absolute signed PCM sample over a nonempty block. INT32_MIN has magnitude 2^31 and is represented by uint32_t. Null/empty input returns false and preserves *peak.

**C99 declaration:**

```c
bool signumera_pcm_peak_i32(const int32_t *samples, size_t count, uint32_t *peak);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_pcm_peak.c`](../tests/test_pcm_peak.c)

### signumera_pcm_rms_i32

Header: [`pcm_rms_i32.h`](../include/signumera/signal/pcm_rms_i32.h)

**Purpose and declared contract:** Rounded RMS of a nonempty signed int32 PCM block; nearest, ties-to-even.

**C99 declaration:**

```c
bool signumera_pcm_rms_i32(const int32_t *samples, uint32_t count, uint32_t *rms);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_pcm_rms.c`](../tests/test_pcm_rms.c). `test_pcm_rms.c` includes 100,000 fixed-seed blocks (1–16 bounded samples) checked against an independent exact integer-square-root and nearest-even reference, plus `INT32_MIN`/`INT32_MAX`, empty/null inputs, and failure-output preservation. Targeted GCC Debug/Release and MSVC Debug/Release tests passed.

### signumera_pulse_period_track_u32

Header: [`pulse_period_track_u32.h`](../include/signumera/signal/pulse_period_track_u32.h)

**Purpose and declared contract:** Call once per captured edge; usable periods are in [1, INT32_MAX].

**C99 declaration:**

```c
bool signumera_pulse_period_track_u32(signumera_pulse_period_state *state, uint32_t timestamp,
                              uint32_t *period, bool *ready);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_pulse_period.c`](../tests/test_pulse_period.c)

### signumera_q_div_round_even

Header: [`q_div_round_even.h`](../include/signumera/signal/q_div_round_even.h)

**Purpose and declared contract:** Compute (a*2^f)/b to int32, nearest-even; f=0..31 and b!=0.

**C99 declaration:**

```c
bool signumera_q_div_round_even(int32_t a, int32_t b, unsigned fractional_bits,
                         int32_t *quotient);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_q_div.c`](../tests/test_q_div.c)

### signumera_ratio_round_even_u32

Header: [`ratio_round_even_u32.h`](../include/signumera/signal/ratio_round_even_u32.h)

**Purpose and declared contract:** Round numerator/denominator to nearest integer, ties to even.

**C99 declaration:**

```c
bool signumera_ratio_round_even_u32(uint32_t numerator, uint32_t denominator,
                             uint32_t *rounded);
```

**Direct tests:** [`test_differential.c`](../tests/test_differential.c), [`test_ratio.c`](../tests/test_ratio.c)

### signumera_wave_cycle_count_u32

Header: [`wave_cycle_count_u32.h`](../include/signumera/signal/wave_cycle_count_u32.h)

**Purpose and declared contract:** Advance Q0.32 phase by increment and count a wrap as one completed cycle. If the cycle count would overflow, return false without changing either state. Phase and cycle counter objects must be distinct/non-overlapping.

**C99 declaration:**

```c
bool signumera_wave_cycle_count_u32(uint32_t *phase_q0_32,
                             uint32_t increment_q0_32,
                             uint32_t *completed_cycles);
```

**Direct tests:** [`test_cycle_count.c`](../tests/test_cycle_count.c), [`test_differential.c`](../tests/test_differential.c)

## Public types

### `signumera_iir_biquad_normalized_q`

Defined in [`iir_biquad_normalize_q.h`](../include/signumera/signal/iir_biquad_normalize_q.h).

```c
typedef struct {
    int32_t b0_q;
    int32_t b1_q;
    int32_t b2_q;
    int32_t a1_q;
    int32_t a2_q;
} signumera_iir_biquad_normalized_q;
```

### `signumera_pulse_period_state`

Defined in [`pulse_period_track_u32.h`](../include/signumera/signal/pulse_period_track_u32.h).

```c
typedef struct { uint32_t last_edge; uint8_t initialized; } signumera_pulse_period_state;
```
