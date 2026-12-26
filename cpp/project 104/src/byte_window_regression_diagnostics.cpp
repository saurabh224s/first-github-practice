#include "codec/byte_window_regression_diagnostics.hpp"
#include <algorithm>
#include <cmath>
namespace codec {
std::optional<ByteWindowRegressionDiagnostics> byte_window_regression_diagnostics(
    const std::span<const std::uint8_t> actual,
    const std::span<const std::uint8_t> predicted) {
    if (actual.empty() || actual.size() != predicted.size()) return std::nullopt;
    long double signed_sum = 0.0L, absolute_sum = 0.0L, squared_sum = 0.0L;
    std::uint8_t maximum = 0;
    for (std::size_t i = 0; i < actual.size(); ++i) {
        const auto error = static_cast<int>(predicted[i]) - static_cast<int>(actual[i]);
        const auto magnitude = static_cast<unsigned>(std::abs(error));
        signed_sum += static_cast<long double>(error);
        absolute_sum += static_cast<long double>(magnitude);
        squared_sum += static_cast<long double>(magnitude) * magnitude;
        maximum = std::max(maximum, static_cast<std::uint8_t>(magnitude));
    }
    const auto count = static_cast<long double>(actual.size());
    const auto mse = squared_sum / count;
    return ByteWindowRegressionDiagnostics{
        actual.size(), static_cast<double>(signed_sum / count),
        static_cast<double>(absolute_sum / count), static_cast<double>(mse),
        static_cast<double>(std::sqrt(mse)), maximum};
}
} // namespace codec
