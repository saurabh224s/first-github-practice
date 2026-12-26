#include "codec/byte_window_error_run_magnitude_correlation.hpp"
#include <algorithm>
#include <cmath>
#include <vector>
namespace codec {
namespace {
int sign_of(int value) noexcept { return (value > 0) - (value < 0); }
struct Run { long double length; long double mean_magnitude; };
std::vector<Run> summarize_runs(std::span<const int> values) {
    std::vector<Run> runs;
    if (values.empty()) return runs;
    int sign = sign_of(values.front());
    std::size_t length = 0;
    long double magnitude_sum = 0.0L;
    for (const int value : values) {
        const int next_sign = sign_of(value);
        if (length != 0 && next_sign != sign) {
            runs.push_back({static_cast<long double>(length), magnitude_sum / static_cast<long double>(length)});
            length = 0;
            magnitude_sum = 0.0L;
        }
        sign = next_sign;
        ++length;
        magnitude_sum += std::fabs(static_cast<long double>(value));
    }
    runs.push_back({static_cast<long double>(length), magnitude_sum / static_cast<long double>(length)});
    return runs;
}
}
ErrorRunMagnitudeCorrelation analyze_error_run_magnitude_correlation(std::span<const int> residuals) {
    ErrorRunMagnitudeCorrelation result;
    result.observation_count = residuals.size();
    const auto runs = summarize_runs(residuals);
    result.run_count = runs.size();
    if (runs.size() < 2) return result;
    long double mean_length = 0.0L, mean_magnitude = 0.0L;
    for (const auto& run : runs) { mean_length += run.length; mean_magnitude += run.mean_magnitude; }
    const long double count = static_cast<long double>(runs.size());
    mean_length /= count;
    mean_magnitude /= count;
    long double covariance = 0.0L, variance_length = 0.0L, variance_magnitude = 0.0L;
    for (const auto& run : runs) {
        const long double dx = run.length - mean_length;
        const long double dy = run.mean_magnitude - mean_magnitude;
        covariance += dx * dy;
        variance_length += dx * dx;
        variance_magnitude += dy * dy;
    }
    if (variance_length == 0.0L || variance_magnitude == 0.0L) return result;
    const long double coefficient = covariance / std::sqrt(variance_length * variance_magnitude);
    result.coefficient = static_cast<double>(std::clamp(coefficient, -1.0L, 1.0L));
    result.defined = true;
    return result;
}
}  // namespace codec
