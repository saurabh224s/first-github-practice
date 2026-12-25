#include "codec/byte_distinct_window.hpp"

#include <algorithm>

namespace codec {

std::vector<std::uint8_t> distinct_bytes_in_window(
    const BytePositionIndex& index,
    const std::size_t begin,
    const std::size_t end) {
    std::vector<std::uint8_t> result;
    if (begin >= end) return result;

    result.reserve(256);
    for (std::size_t value = 0; value < index.positions.size(); ++value) {
        const auto& positions = index.positions[value];
        const auto first = std::lower_bound(positions.begin(), positions.end(), begin);
        if (first != positions.end() && *first < end) {
            result.push_back(static_cast<std::uint8_t>(value));
        }
    }
    return result;
}

}  // namespace codec
