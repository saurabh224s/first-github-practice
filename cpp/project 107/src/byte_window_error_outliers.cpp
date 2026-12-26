#include "codec/byte_window_error_outliers.hpp"
#include <array>
#include <cmath>
namespace codec {
namespace {
constexpr std::size_t bins = 511;
int nearest_rank(const std::array<std::size_t, bins>& frequencies,
                 std::size_t count, double probability) noexcept {
    const auto rank = static_cast<std::size_t>(std::ceil(probability * static_cast<double>(count)));
    std::size_t cumulative = 0;
    for (std::size_t i = 0; i < frequencies.size(); ++i) {
        cumulative += frequencies[i];
        if (cumulative >= rank) return static_cast<int>(i) - 255;
    }
    return 0; // Unreachable when the histogram count invariant holds.
}
}
std::optional<ByteWindowErrorOutliers>
byte_window_error_outliers(std::span<const std::uint8_t> actual,
                           std::span<const std::uint8_t> predicted) {
    if (actual.empty() || actual.size() != predicted.size()) return std::nullopt;
    std::array<std::size_t, bins> frequencies{};
    ByteWindowErrorOutliers result;
    result.count = actual.size();
    result.residuals.reserve(actual.size());
    for (std::size_t i = 0; i < actual.size(); ++i) {
        const int error = static_cast<int>(predicted[i]) - static_cast<int>(actual[i]);
        result.residuals.push_back(error);
        ++frequencies[static_cast<std::size_t>(error + 255)];
    }
    result.q1 = nearest_rank(frequencies, result.count, 0.25);
    result.q3 = nearest_rank(frequencies, result.count, 0.75);
    result.interquartile_range = result.q3 - result.q1;
    result.lower_fence = static_cast<double>(result.q1) - 1.5 * static_cast<double>(result.interquartile_range);
    result.upper_fence = static_cast<double>(result.q3) + 1.5 * static_cast<double>(result.interquartile_range);
    for (std::size_t i = 0; i < result.residuals.size(); ++i) {
        const double error = static_cast<double>(result.residuals[i]);
        if (error < result.lower_fence || error > result.upper_fence) result.outlier_indices.push_back(i);
    }
    return result;
}
} // namespace codec
