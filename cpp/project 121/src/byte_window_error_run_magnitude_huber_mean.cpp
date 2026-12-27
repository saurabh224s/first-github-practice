#include "codec/byte_window_error_run_magnitude_huber_mean.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace codec {
namespace {
int sign_of(int value) noexcept { return (value > 0) - (value < 0); }
long double score(long double location, const std::vector<ErrorRunMagnitude>& runs, long double delta) {
    long double total = 0.0L;
    for (const auto& run : runs)
        total += std::clamp(run.mean_absolute_magnitude - location, -delta, delta);
    return total;
}
}
ErrorRunMagnitudeHuberMean huber_mean_of_error_run_magnitudes(std::span<const int> residuals, long double delta) {
    if (!std::isfinite(delta) || delta <= 0.0L)
        throw std::invalid_argument("Huber delta must be finite and positive");
    ErrorRunMagnitudeHuberMean result;
    result.observation_count = residuals.size(); result.delta = delta;
    if (residuals.empty()) return result;
    std::size_t start = 0, length = 0;
    int run_sign = sign_of(residuals.front());
    long double magnitude_sum = 0.0L;
    const auto finish_run = [&] {
        result.runs.push_back({start, length, magnitude_sum / static_cast<long double>(length)});
    };
    for (std::size_t i = 0; i < residuals.size(); ++i) {
        const int current_sign = sign_of(residuals[i]);
        if (length != 0 && current_sign != run_sign) {
            finish_run(); start = i; length = 0; magnitude_sum = 0.0L; run_sign = current_sign;
        }
        magnitude_sum += std::fabs(static_cast<long double>(residuals[i])); ++length;
    }
    finish_run();
    long double sum = 0.0L;
    long double low = result.runs.front().mean_absolute_magnitude, high = low;
    for (const auto& run : result.runs) {
        const auto value = run.mean_absolute_magnitude;
        sum += value; low = std::min(low, value); high = std::max(high, value);
    }
    result.arithmetic_mean_of_run_means = sum / static_cast<long double>(result.runs.size());
    // The score is continuous and non-increasing in location. Bisection on
    // [minimum, maximum] deterministically solves score(location) == 0.
    for (std::size_t i = 0; i < 128 && high > low; ++i) {
        const long double middle = low + (high - low) / 2.0L;
        if (score(middle, result.runs, delta) > 0.0L) low = middle;
        else high = middle;
        ++result.iterations;
    }
    result.huber_mean_of_run_means = low + (high - low) / 2.0L;
    return result;
}
}
