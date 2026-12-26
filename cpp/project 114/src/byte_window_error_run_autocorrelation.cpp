#include "codec/byte_window_error_run_autocorrelation.hpp"
#include <algorithm>
#include <cmath>
#include <vector>
namespace codec {
namespace {
int sign_of(int value) noexcept { return (value > 0) - (value < 0); }
std::vector<double> run_lengths(std::span<const int> residuals) {
    std::vector<double> lengths;
    if (residuals.empty()) return lengths;
    std::size_t current = 1;
    int sign = sign_of(residuals.front());
    for (std::size_t i = 1; i < residuals.size(); ++i) {
        const int next = sign_of(residuals[i]);
        if (next == sign) ++current;
        else { lengths.push_back(static_cast<double>(current)); current = 1; sign = next; }
    }
    lengths.push_back(static_cast<double>(current));
    return lengths;
}
}
ErrorRunAutocorrelation analyze_error_run_autocorrelation(
    std::span<const int> residuals, std::size_t lag) {
    ErrorRunAutocorrelation result;
    result.observation_count = residuals.size();
    result.lag = lag;
    const auto lengths = run_lengths(residuals);
    result.run_count = lengths.size();
    if (lengths.empty()) return result;
    if (lag == 0) { result.coefficient = 1.0; result.defined = true; return result; }
    if (lag >= lengths.size()) return result;
    const std::size_t pairs = lengths.size() - lag;
    if (pairs < 2) return result;
    double mean_x = 0.0, mean_y = 0.0;
    for (std::size_t i = 0; i < pairs; ++i) {
        mean_x += lengths[i]; mean_y += lengths[i + lag];
    }
    mean_x /= static_cast<double>(pairs);
    mean_y /= static_cast<double>(pairs);
    double covariance = 0.0, variance_x = 0.0, variance_y = 0.0;
    for (std::size_t i = 0; i < pairs; ++i) {
        const double dx = lengths[i] - mean_x, dy = lengths[i + lag] - mean_y;
        covariance += dx * dy; variance_x += dx * dx; variance_y += dy * dy;
    }
    if (variance_x == 0.0 || variance_y == 0.0) return result;
    result.coefficient = std::clamp(covariance / std::sqrt(variance_x * variance_y), -1.0, 1.0);
    result.defined = true;
    return result;
}
}  // namespace codec
