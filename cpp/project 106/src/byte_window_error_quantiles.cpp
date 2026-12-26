#include "codec/byte_window_error_quantiles.hpp"
#include <cmath>
namespace codec {
std::optional<int> ByteWindowErrorQuantiles::quantile(double probability) const noexcept {
    if (count == 0 || !std::isfinite(probability) || probability <= 0.0 || probability > 1.0) return std::nullopt;
    const auto rank = static_cast<std::size_t>(std::ceil(probability * static_cast<double>(count)));
    std::size_t cumulative = 0;
    for (std::size_t i = 0; i < frequencies.size(); ++i) {
        cumulative += frequencies[i];
        if (cumulative >= rank) return static_cast<int>(i) - 255;
    }
    return std::nullopt;
}
std::optional<ByteWindowErrorQuantiles>
byte_window_error_quantiles(std::span<const std::uint8_t> actual,
                            std::span<const std::uint8_t> predicted) {
    if (actual.empty() || actual.size() != predicted.size()) return std::nullopt;
    ByteWindowErrorQuantiles result;
    result.count = actual.size();
    for (std::size_t i = 0; i < actual.size(); ++i) {
        const int error = static_cast<int>(predicted[i]) - static_cast<int>(actual[i]);
        ++result.frequencies[static_cast<std::size_t>(error + 255)];
    }
    return result;
}
} // namespace codec
