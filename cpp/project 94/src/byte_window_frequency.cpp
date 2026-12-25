#include "codec/byte_window_frequency.hpp"

#include <algorithm>
#include <iterator>

namespace codec {

std::array<std::size_t, 256> byte_frequency_in_window(
    const BytePositionIndex& index,
    const std::size_t begin,
    const std::size_t end) {
    std::array<std::size_t, 256> frequencies{};
    if (begin >= end) {
        return frequencies;
    }

    for (std::size_t value = 0; value < index.positions.size(); ++value) {
        const auto& positions = index.positions[value];
        const auto first = std::lower_bound(positions.begin(), positions.end(), begin);
        const auto last = std::lower_bound(first, positions.end(), end);
        frequencies[value] = static_cast<std::size_t>(std::distance(first, last));
    }
    return frequencies;
}

}  // namespace codec
