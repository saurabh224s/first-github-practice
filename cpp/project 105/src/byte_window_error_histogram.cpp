#include "codec/byte_window_error_histogram.hpp"
namespace codec {
std::optional<ByteWindowErrorHistogram>
byte_window_error_histogram(std::span<const std::uint8_t> actual,
                            std::span<const std::uint8_t> predicted) {
    if (actual.empty() || actual.size() != predicted.size()) return std::nullopt;
    ByteWindowErrorHistogram result{};
    result.count = actual.size();
    for (std::size_t i = 0; i < actual.size(); ++i) {
        const int error = static_cast<int>(predicted[i]) - static_cast<int>(actual[i]);
        ++result.frequencies[static_cast<std::size_t>(error + 255)];
    }
    return result;
}
} // namespace codec
