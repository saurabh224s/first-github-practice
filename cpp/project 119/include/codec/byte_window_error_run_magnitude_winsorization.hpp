#pragma once
#include <cstddef>
#include <span>
#include <vector>

namespace codec {
struct WinsorizedRunMagnitude {
    std::size_t start_index{};
    std::size_t length{};
    long double original_mean_absolute_magnitude{};
    long double winsorized_mean_absolute_magnitude{};
    bool was_clamped{};
};
struct ErrorRunMagnitudeWinsorization {
    std::size_t observation_count{};
    std::size_t run_count{};
    std::vector<WinsorizedRunMagnitude> runs;
    long double first_quartile{};
    long double third_quartile{};
    long double interquartile_range{};
    long double lower_fence{};
    long double upper_fence{};
    long double original_mean_of_run_means{};
    long double winsorized_mean_of_run_means{};
    std::size_t lower_clamped_count{};
    std::size_t upper_clamped_count{};
};
// Uses nearest-rank Q1/Q3 and Tukey 1.5*IQR fences. Values beyond a fence
// are clamped to that fence; input residuals and run boundaries are unchanged.
[[nodiscard]] ErrorRunMagnitudeWinsorization winsorize_error_run_magnitudes(std::span<const int> residuals);
} // namespace codec
