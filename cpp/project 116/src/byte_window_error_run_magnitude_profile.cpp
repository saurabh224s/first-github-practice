#include "codec/byte_window_error_run_magnitude_profile.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace codec {
namespace {
int sign_of(int value) noexcept { return (value > 0) - (value < 0); }
long double magnitude_of(int value) noexcept {
    return std::fabs(static_cast<long double>(value));
}
}  // namespace

ErrorRunMagnitudeProfile analyze_error_run_magnitude_profile(
    std::span<const int> residuals) {
    ErrorRunMagnitudeProfile result;
    result.observation_count = residuals.size();
    if (residuals.empty()) return result;

    std::size_t start = 0;
    int current_sign = sign_of(residuals.front());
    long double run_sum = 0.0L;
    int run_peak = 0;

    const auto finish_run = [&](std::size_t end, ErrorRunMagnitudeProfile& profile,
                                long double sum, int peak, int sign,
                                std::size_t run_start) {
        const std::size_t length = end - run_start;
        const long double mean = sum / static_cast<long double>(length);
        profile.runs.push_back({run_start, length, sign, sum, mean, peak});
        profile.total_absolute_magnitude += sum;
    };

    for (std::size_t i = 0; i < residuals.size(); ++i) {
        const int value = residuals[i];
        const int next_sign = sign_of(value);
        if (i != start && next_sign != current_sign) {
            finish_run(i, result, run_sum, run_peak, current_sign, start);
            start = i;
            current_sign = next_sign;
            run_sum = 0.0L;
            run_peak = 0;
        }
        const long double magnitude = magnitude_of(value);
        run_sum += magnitude;
        const long double bounded = std::min(
            magnitude, static_cast<long double>(std::numeric_limits<int>::max()));
        run_peak = std::max(run_peak, static_cast<int>(bounded));
    }
    finish_run(residuals.size(), result, run_sum, run_peak, current_sign, start);

    result.run_count = result.runs.size();
    result.minimum_run_mean_magnitude = result.runs.front().mean_absolute_magnitude;
    result.maximum_run_mean_magnitude = result.runs.front().mean_absolute_magnitude;
    for (const auto& run : result.runs) {
        result.mean_run_magnitude += run.mean_absolute_magnitude;
        result.minimum_run_mean_magnitude =
            std::min(result.minimum_run_mean_magnitude, run.mean_absolute_magnitude);
        result.maximum_run_mean_magnitude =
            std::max(result.maximum_run_mean_magnitude, run.mean_absolute_magnitude);
    }
    if (result.run_count != 0) {
        result.mean_run_magnitude /= static_cast<long double>(result.run_count);
    }
    return result;
}

}  // namespace codec
