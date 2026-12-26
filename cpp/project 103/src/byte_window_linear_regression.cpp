#include "codec/byte_window_linear_regression.hpp"

#include <algorithm>

namespace codec {

std::optional<ByteWindowLinearRegression> byte_window_linear_regression(
    const std::span<const std::uint8_t> predictor,
    const std::span<const std::uint8_t> response) {
    if (predictor.size() != response.size() || predictor.size() < 2) {
        return std::nullopt;
    }

    const long double count = static_cast<long double>(predictor.size());
    long double x_sum = 0.0L;
    long double y_sum = 0.0L;
    for (std::size_t i = 0; i < predictor.size(); ++i) {
        x_sum += static_cast<long double>(predictor[i]);
        y_sum += static_cast<long double>(response[i]);
    }

    const long double x_mean = x_sum / count;
    const long double y_mean = y_sum / count;
    long double xx = 0.0L;
    long double yy = 0.0L;
    long double xy = 0.0L;
    for (std::size_t i = 0; i < predictor.size(); ++i) {
        const long double dx = static_cast<long double>(predictor[i]) - x_mean;
        const long double dy = static_cast<long double>(response[i]) - y_mean;
        xx += dx * dx;
        yy += dy * dy;
        xy += dx * dy;
    }

    if (xx == 0.0L) {
        return std::nullopt;
    }

    const long double slope = xy / xx;
    const long double intercept = y_mean - slope * x_mean;
    const long double x_variance = xx / count;
    const long double y_variance = yy / count;
    const long double covariance = xy / count;

    std::optional<double> r_squared;
    if (yy > 0.0L) {
        const long double value = (xy * xy) / (xx * yy);
        r_squared = static_cast<double>(std::clamp(value, 0.0L, 1.0L));
    }

    return ByteWindowLinearRegression{
        predictor.size(),
        static_cast<double>(x_mean),
        static_cast<double>(y_mean),
        static_cast<double>(slope),
        static_cast<double>(intercept),
        static_cast<double>(x_variance),
        static_cast<double>(y_variance),
        static_cast<double>(covariance),
        r_squared};
}

}  // namespace codec
