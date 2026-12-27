#pragma once
#include <cstddef>
#include <span>
#include <vector>
namespace codec {
struct ErrorRunMagnitude {
    std::size_t start_index{};
    std::size_t length{};
    long double mean_absolute_magnitude{};
};
struct ErrorRunMagnitudeTrimmedMean {
    std::size_t observation_count{};
    std::vector<ErrorRunMagnitude> runs;
    std::vector<std::size_t> retained_run_indices;
    std::vector<std::size_t> trimmed_run_indices;
    std::size_t trim_each_tail_count{};
    long double original_mean_of_run_means{};
    long double trimmed_mean_of_run_means{};
};
// Removes k smallest and k largest derived run means from the aggregate only.
// Throws std::invalid_argument if trimming would remove every run.
[[nodiscard]] ErrorRunMagnitudeTrimmedMean trimmed_mean_of_error_run_magnitudes(
    std::span<const int> residuals, std::size_t trim_each_tail_count = 0);
} // namespace codec
