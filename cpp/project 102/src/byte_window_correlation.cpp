#include "codec/byte_window_correlation.hpp"

#include <cmath>

namespace codec {

std::optional<ByteWindowCorrelation> byte_window_correlation(
    const std::span<const std::uint8_t> left,
    const std::span<const std::uint8_t> right) {
    if (left.size() != right.size() || left.size() < 2) {
        return std::nullopt;
    }

    const long double count = static_cast<long double>(left.size());
    long double left_sum = 0.0L;
    long double right_sum = 0.0L;
    for (std::size_t i = 0; i < left.size(); ++i) {
        left_sum += static_cast<long double>(left[i]);
        right_sum += static_cast<long double>(right[i]);
    }

    const long double left_mean = left_sum / count;
    const long double right_mean = right_sum / count;
    long double covariance_sum = 0.0L;
    long double left_square_sum = 0.0L;
    long double right_square_sum = 0.0L;

    for (std::size_t i = 0; i < left.size(); ++i) {
        const long double left_delta =
            static_cast<long double>(left[i]) - left_mean;
        const long double right_delta =
            static_cast<long double>(right[i]) - right_mean;
        covariance_sum += left_delta * right_delta;
        left_square_sum += left_delta * left_delta;
        right_square_sum += right_delta * right_delta;
    }

    const long double covariance = covariance_sum / count;
    const long double left_variance = left_square_sum / count;
    const long double right_variance = right_square_sum / count;

    std::optional<double> correlation;
    if (left_variance > 0.0L && right_variance > 0.0L) {
        const long double denominator =
            std::sqrt(left_variance) * std::sqrt(right_variance);
        long double value = covariance / denominator;
        // Round-off can move a mathematically bounded result slightly outside.
        value = value < -1.0L ? -1.0L : value;
        value = value > 1.0L ? 1.0L : value;
        correlation = static_cast<double>(value);
    }

    return ByteWindowCorrelation{
        left.size(),
        static_cast<double>(left_mean),
        static_cast<double>(right_mean),
        static_cast<double>(covariance),
        static_cast<double>(left_variance),
        static_cast<double>(right_variance),
        correlation
    };
}

}  // namespace codec
