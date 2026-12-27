#include "codec/byte_window_error_run_magnitude_winsorization.hpp"
#include <algorithm>
#include <cmath>

namespace codec {
namespace {
int sign_of(int value) noexcept { return (value > 0) - (value < 0); }
long double nearest_rank(const std::vector<long double>& sorted, long double p) {
    if (sorted.empty()) return 0.0L;
    const auto rank = static_cast<std::size_t>(std::ceil(p * static_cast<long double>(sorted.size())));
    return sorted[std::max<std::size_t>(1, rank) - 1];
}
}
ErrorRunMagnitudeWinsorization winsorize_error_run_magnitudes(std::span<const int> residuals) {
    ErrorRunMagnitudeWinsorization result;
    result.observation_count = residuals.size();
    if (residuals.empty()) return result;

    std::vector<long double> magnitudes;
    std::size_t start = 0;
    std::size_t length = 0;
    int run_sign = sign_of(residuals.front());
    long double sum = 0.0L;
    const auto finish_run = [&] {
        magnitudes.push_back(sum / static_cast<long double>(length));
        result.runs.push_back({start, length, magnitudes.back(), magnitudes.back(), false});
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
    auto sorted = magnitudes;
    std::sort(sorted.begin(), sorted.end());
    result.first_quartile = nearest_rank(sorted, 0.25L);
    result.third_quartile = nearest_rank(sorted, 0.75L);
    result.interquartile_range = result.third_quartile - result.first_quartile;
    result.lower_fence = result.first_quartile - 1.5L * result.interquartile_range;
    result.upper_fence = result.third_quartile + 1.5L * result.interquartile_range;

    long double original_sum = 0.0L;
    long double adjusted_sum = 0.0L;
    for (auto& run : result.runs) {
        original_sum += run.original_mean_absolute_magnitude;
        if (run.original_mean_absolute_magnitude < result.lower_fence) {
            run.winsorized_mean_absolute_magnitude = result.lower_fence;
            run.was_clamped = true;
            ++result.lower_clamped_count;
        } else if (run.original_mean_absolute_magnitude > result.upper_fence) {
            run.winsorized_mean_absolute_magnitude = result.upper_fence;
            run.was_clamped = true;
            ++result.upper_clamped_count;
        }
        adjusted_sum += run.winsorized_mean_absolute_magnitude;
    }
    const auto count = static_cast<long double>(result.run_count);
    result.original_mean_of_run_means = original_sum / count;
    result.winsorized_mean_of_run_means = adjusted_sum / count;
    return result;
}
} // namespace codec
