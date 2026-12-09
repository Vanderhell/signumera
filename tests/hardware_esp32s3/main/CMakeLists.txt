set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/test_abs_sum.c"
"${ROOT}/tests/test_antisymmetry.c"
"${ROOT}/tests/test_composition.c"
"${ROOT}/tests/test_cycle_count.c"
"${ROOT}/tests/test_differential.c"
"${ROOT}/tests/test_fir_energy.c"
"${ROOT}/tests/test_fir_symmetry.c"
"${ROOT}/tests/test_frequency_bin.c"
"${ROOT}/tests/test_gain.c"
"${ROOT}/tests/test_iir_biquad_dc.c"
"${ROOT}/tests/test_iir_normalize.c"
"${ROOT}/tests/test_iir_stability.c"
"${ROOT}/tests/test_mod_interval.c"
"${ROOT}/tests/test_mod_window_overlap.c"
"${ROOT}/tests/test_pcm_peak.c"
"${ROOT}/tests/test_pcm_rms.c"
"${ROOT}/tests/test_pulse_period.c"
"${ROOT}/tests/test_q_div.c"
"${ROOT}/tests/test_ratio.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/signumera_edge_duty_q.c"
"${ROOT}/src/signumera_edge_frequency_q.c"
"${ROOT}/src/signumera_fir_abs_sum_coeff_q.c"
"${ROOT}/src/signumera_fir_antisymmetry_check_q.c"
"${ROOT}/src/signumera_fir_gain_dc_q.c"
"${ROOT}/src/signumera_fir_gain_nyquist_q.c"
"${ROOT}/src/signumera_fir_symmetry_check_q.c"
"${ROOT}/src/signumera_fir_tap_energy_q.c"
"${ROOT}/src/signumera_frequency_bin_from_hz_u32.c"
"${ROOT}/src/signumera_iir_biquad_dc_q.c"
"${ROOT}/src/signumera_iir_biquad_normalize_q.c"
"${ROOT}/src/signumera_iir_stability2_check_q.c"
"${ROOT}/src/signumera_mod_interval_contains_u32.c"
"${ROOT}/src/signumera_mod_window_overlap_u32.c"
"${ROOT}/src/signumera_pcm_peak_i32.c"
"${ROOT}/src/signumera_pcm_rms_i32.c"
"${ROOT}/src/signumera_pulse_period_track_u32.c"
"${ROOT}/src/signumera_q_div_round_even.c"
"${ROOT}/src/signumera_ratio_round_even_u32.c"
"${ROOT}/src/signumera_wave_cycle_count_u32.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/test_abs_sum.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/test_antisymmetry.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/test_composition.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/test_cycle_count.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/test_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/test_fir_energy.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/test_fir_symmetry.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/test_frequency_bin.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/test_gain.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/test_iir_biquad_dc.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/test_iir_normalize.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/test_iir_stability.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/test_mod_interval.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/test_mod_window_overlap.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/test_pcm_peak.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/test_pcm_rms.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/test_pulse_period.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
set_source_files_properties("${ROOT}/tests/test_q_div.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_17)
set_source_files_properties("${ROOT}/tests/test_ratio.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_18)
