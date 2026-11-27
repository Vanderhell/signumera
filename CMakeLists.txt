cmake_minimum_required(VERSION 3.16)
project(Signumera VERSION 0.2.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(SIGNUMERA_BUILD_TESTS "Build Signumera validation tests" OFF)
option(SIGNUMERA_BUILD_EXAMPLES "Build Signumera examples" OFF)
option(SIGNUMERA_STRICT_WARNINGS "Treat supported compiler warnings as errors" ON)

function(signumera_apply_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
        if(SIGNUMERA_STRICT_WARNINGS)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
        if(SIGNUMERA_STRICT_WARNINGS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()
endfunction()

add_library(signumera STATIC
    src/signumera_edge_duty_q.c
    src/signumera_edge_frequency_q.c
    src/signumera_fir_abs_sum_coeff_q.c
    src/signumera_fir_antisymmetry_check_q.c
    src/signumera_fir_gain_dc_q.c
    src/signumera_fir_gain_nyquist_q.c
    src/signumera_fir_symmetry_check_q.c
    src/signumera_fir_tap_energy_q.c
    src/signumera_frequency_bin_from_hz_u32.c
    src/signumera_iir_biquad_dc_q.c
    src/signumera_iir_biquad_normalize_q.c
    src/signumera_iir_stability2_check_q.c
    src/signumera_mod_interval_contains_u32.c
    src/signumera_mod_window_overlap_u32.c
    src/signumera_pcm_peak_i32.c
    src/signumera_pcm_rms_i32.c
    src/signumera_pulse_period_track_u32.c
    src/signumera_q_div_round_even.c
    src/signumera_ratio_round_even_u32.c
    src/signumera_wave_cycle_count_u32.c
)
add_library(Signumera::Signumera ALIAS signumera)
target_compile_features(signumera PUBLIC c_std_99)
set_target_properties(signumera PROPERTIES
    C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO EXPORT_NAME Signumera)
target_include_directories(signumera PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
signumera_apply_warnings(signumera)

if(SIGNUMERA_BUILD_EXAMPLES)
    add_executable(signumera_example_minimal examples/minimal.c)
    target_link_libraries(signumera_example_minimal PRIVATE Signumera::Signumera)
    target_compile_features(signumera_example_minimal PRIVATE c_std_99)
    set_target_properties(signumera_example_minimal PROPERTIES
        C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
    signumera_apply_warnings(signumera_example_minimal)
endif()

if(SIGNUMERA_BUILD_TESTS)
    enable_testing()
    enable_language(CXX)
    set(SIGNUMERA_TESTS
        abs_sum
        antisymmetry
        composition
        cycle_count
        differential
        fir_energy
        fir_symmetry
        frequency_bin
        gain
        iir_biquad_dc
        iir_normalize
        iir_stability
        mod_interval
        mod_window_overlap
        pcm_peak
        pcm_rms
        pulse_period
        q_div
        ratio
    )
    foreach(test_name IN LISTS SIGNUMERA_TESTS)
        add_executable(signumera_test_${test_name} tests/test_${test_name}.c)
        target_link_libraries(signumera_test_${test_name} PRIVATE Signumera::Signumera)
        target_compile_features(signumera_test_${test_name} PRIVATE c_std_99)
        set_target_properties(signumera_test_${test_name} PROPERTIES
            C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
        if(MSVC)
            target_compile_options(signumera_test_${test_name} PRIVATE /UNDEBUG)
        else()
            target_compile_options(signumera_test_${test_name} PRIVATE -UNDEBUG)
        endif()
        signumera_apply_warnings(signumera_test_${test_name})
        if(test_name STREQUAL "differential" AND NOT MSVC)
            target_link_libraries(signumera_test_${test_name} PRIVATE m)
        endif()
        add_test(NAME signumera.${test_name} COMMAND signumera_test_${test_name})
    endforeach()

    set(SIGNUMERA_PUBLIC_HEADERS
        edge_duty_q.h
        edge_frequency_q.h
        fir_abs_sum_coeff_q.h
        fir_antisymmetry_check_q.h
        fir_gain_dc_q.h
        fir_gain_nyquist_q.h
        fir_symmetry_check_q.h
        fir_tap_energy_q.h
        frequency_bin_from_hz_u32.h
        iir_biquad_dc_q.h
        iir_biquad_normalize_q.h
        iir_stability2_check_q.h
        mod_interval_contains_u32.h
        mod_window_overlap_u32.h
        pcm_peak_i32.h
        pcm_rms_i32.h
        pulse_period_track_u32.h
        q_div_round_even.h
        ratio_round_even_u32.h
        wave_cycle_count_u32.h
    )
    foreach(header IN LISTS SIGNUMERA_PUBLIC_HEADERS)
        string(REPLACE ".h" "" header_test_name "${header}")
        set(header_smoke_source "${CMAKE_CURRENT_BINARY_DIR}/header_${header_test_name}.c")
        file(WRITE "${header_smoke_source}" "#include <signumera/signal/${header}>\nint main(void) { return 0; }\n")
        add_executable(signumera_header_${header_test_name} "${header_smoke_source}")
        target_link_libraries(signumera_header_${header_test_name} PRIVATE Signumera::Signumera)
        target_compile_features(signumera_header_${header_test_name} PRIVATE c_std_99)
        set_target_properties(signumera_header_${header_test_name} PROPERTIES
            C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
        signumera_apply_warnings(signumera_header_${header_test_name})
        add_test(NAME signumera.header.${header_test_name}
            COMMAND signumera_header_${header_test_name})
    endforeach()

    set(SIGNUMERA_CPP_SMOKE "")
    foreach(header IN LISTS SIGNUMERA_PUBLIC_HEADERS)
        string(APPEND SIGNUMERA_CPP_SMOKE "#include <signumera/signal/${header}>\n")
    endforeach()
    string(APPEND SIGNUMERA_CPP_SMOKE
        "int main() { uint32_t duty = 0; return signumera_edge_duty_q(1u, 2u, &duty) && duty == 32768u ? 0 : 1; }\n")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/headers_cpp.cpp" "${SIGNUMERA_CPP_SMOKE}")
    add_executable(signumera_headers_cpp "${CMAKE_CURRENT_BINARY_DIR}/headers_cpp.cpp")
    target_link_libraries(signumera_headers_cpp PRIVATE Signumera::Signumera)
    signumera_apply_warnings(signumera_headers_cpp)
    add_test(NAME signumera.headers_cpp COMMAND signumera_headers_cpp)
endif()

install(TARGETS signumera EXPORT SignumeraTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT SignumeraTargets FILE SignumeraTargets.cmake NAMESPACE Signumera::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Signumera)
configure_package_config_file(cmake/SignumeraConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/SignumeraConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Signumera)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/SignumeraConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMinorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/SignumeraConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/SignumeraConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Signumera)
