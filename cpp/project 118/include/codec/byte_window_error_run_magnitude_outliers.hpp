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
struct ErrorRunMagnitudeOutliers {
    std::size_t observation_count{};
    std::size_t run_count{};
    std::vector<ErrorRunMagnitude> runs;
    std::vector<long double> sorted_run_mean_magnitudes;
    long double first_quartile{};
    long double third_quartile{};
    long double interquartile_range{};
    long double lower_fence{};
    long double upper_fence{};
    std::vector<std::size_t> outlier_run_indices;
};
// Quartiles use nearest-rank; Tukey fences are Q1 -/+ 1.5 * IQR.
// Outlier indices refer to runs in their original input order.
[[nodiscard]] ErrorRunMagnitudeOutliers analyze_error_run_magnitude_outliers(std::span<const int> residuals);
}  // namespace codec
