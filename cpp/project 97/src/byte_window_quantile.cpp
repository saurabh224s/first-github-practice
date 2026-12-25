#include "codec/byte_window_quantile.hpp"
#include "codec/byte_window_frequency.hpp"
namespace codec {
std::optional<std::uint8_t> byte_quantile_in_window(
    const BytePositionIndex& index, const std::size_t begin,
    const std::size_t end, const std::size_t rank) {
    if (begin >= end) return std::nullopt;
    const auto frequencies = byte_frequency_in_window(index, begin, end);
    std::size_t remaining = rank;
    for (std::size_t value = 0; value < frequencies.size(); ++value) {
        if (remaining < frequencies[value])
            return static_cast<std::uint8_t>(value);
        remaining -= frequencies[value];
    }
    return std::nullopt;
}
}  // namespace codec
