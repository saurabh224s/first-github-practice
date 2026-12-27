#include "codec/byte_window_error_run_magnitude_outliers.hpp"
#include <algorithm>
#include <cmath>

namespace codec {
namespace {
int sign_of(int value) noexcept { return (value > 0) - (value < 0); }
long double nearest_rank(const std::vector<long double>& values, long double p) {
    if (values.empty()) return 0.0L;
    const auto rank = static_cast<std::size_t>(std::ceil(p * static_cast<long double>(values.size())));
    return values[std::max<std::size_t>(1, rank) - 1];
}
}
ErrorRunMagnitudeOutliers analyze_error_run_magnitude_outliers(std::span<const int> residuals) {
    ErrorRunMagnitudeOutliers result;
    result.observation_count = residuals.size();
    if (residuals.empty()) return result;

    std::size_t start = 0;
    std::size_t length = 0;
    int run_sign = sign_of(residuals.front());
    long double sum = 0.0L;
    const auto finish_run = [&] {
        result.runs.push_back({start, length, sum / static_cast<long double>(length)});
    };

    for (std::size_t i = 0; i < residuals.size(); ++i) {
        const int current_sign = sign_of(residuals[i]);
        if (length != 0 && current_sign != run_sign) {
            finish_run();
            start = i;
            length = 0;
            sum = 0.0L;
            run_sign = current_sign;
        }
        sum += std::fabs(static_cast<long double>(residuals[i]));
        ++length;
    }
    finish_run();

    result.run_count = result.runs.size();
    result.sorted_run_mean_magnitudes.reserve(result.run_count);
    for (const auto& run : result.runs)
        result.sorted_run_mean_magnitudes.push_back(run.mean_absolute_magnitude);
    std::sort(result.sorted_run_mean_magnitudes.begin(), result.sorted_run_mean_magnitudes.end());

    const auto& sorted = result.sorted_run_mean_magnitudes;
    result.first_quartile = nearest_rank(sorted, 0.25L);
    result.third_quartile = nearest_rank(sorted, 0.75L);
    result.interquartile_range = result.third_quartile - result.first_quartile;
    result.lower_fence = result.first_quartile - 1.5L * result.interquartile_range;
    result.upper_fence = result.third_quartile + 1.5L * result.interquartile_range;

    for (std::size_t i = 0; i < result.runs.size(); ++i) {
        const auto magnitude = result.runs[i].mean_absolute_magnitude;
        if (magnitude < result.lower_fence || magnitude > result.upper_fence)
            result.outlier_run_indices.push_back(i);
    }
    return result;
}
}  // namespace codec
