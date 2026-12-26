#include "codec/byte_window_error_mad.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace codec {
namespace {
double median_of(std::vector<double> values) {
    std::sort(values.begin(), values.end());
    const auto n = values.size();
    if (n % 2U != 0U) return values[n / 2U];
    return (values[n / 2U - 1U] + values[n / 2U]) / 2.0;
}
} // namespace

std::optional<ByteWindowErrorMad>
byte_window_error_mad(std::span<const std::uint8_t> actual,
                      std::span<const std::uint8_t> predicted) {
    if (actual.empty() || actual.size() != predicted.size()) return std::nullopt;

    ByteWindowErrorMad result;
    result.residuals.reserve(actual.size());
    std::vector<double> values;
    values.reserve(actual.size());

    for (std::size_t i = 0; i < actual.size(); ++i) {
        const int residual = static_cast<int>(predicted[i]) -
                             static_cast<int>(actual[i]);
        result.residuals.push_back(residual);
        values.push_back(static_cast<double>(residual));
    }

    result.median = median_of(values);
    std::vector<double> deviations;
    deviations.reserve(values.size());
    for (const double value : values)
        deviations.push_back(std::abs(value - result.median));

    result.median_absolute_deviation = median_of(std::move(deviations));
    result.robust_sigma = 1.4826 * result.median_absolute_deviation;
    constexpr double kOutlierScale = 3.0;
    const double radius = kOutlierScale * result.robust_sigma;
    result.lower_fence = result.median - radius;
    result.upper_fence = result.median + radius;

    for (std::size_t i = 0; i < result.residuals.size(); ++i) {
        const double value = static_cast<double>(result.residuals[i]);
        if (value < result.lower_fence || value > result.upper_fence)
            result.outlier_indices.push_back(i);
    }
    return result;
}

} // namespace codec
