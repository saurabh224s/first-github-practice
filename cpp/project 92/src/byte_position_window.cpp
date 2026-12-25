#include "codec/byte_position_window.hpp"

#include <algorithm>
#include <iterator>

namespace codec {

BytePositionWindow position_window(
    const BytePositionIndex& index,
    const std::uint8_t value,
    const std::size_t begin,
    const std::size_t end) noexcept {
    if (begin >= end) {
        return {};
    }

    const auto& matches = index.positions[value];
    const auto first = std::lower_bound(matches.begin(), matches.end(), begin);
    const auto last = std::lower_bound(first, matches.end(), end);
    return {
        static_cast<std::size_t>(std::distance(matches.begin(), first)),
        static_cast<std::size_t>(std::distance(matches.begin(), last))
    };
}

}  // namespace codec
