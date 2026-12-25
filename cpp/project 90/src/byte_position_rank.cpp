#include "codec/byte_position_rank.hpp"

#include <algorithm>
#include <stdexcept>

namespace codec {

std::size_t rank_before(
    const BytePositionIndex& index,
    const std::uint8_t value,
    const std::size_t end_position) noexcept {
    const auto& matches = index.positions[value];
    return static_cast<std::size_t>(
        std::lower_bound(matches.begin(), matches.end(), end_position) -
        matches.begin());
}

std::size_t rank_in_range(
    const BytePositionIndex& index,
    const std::uint8_t value,
    const std::size_t begin_position,
    const std::size_t end_position) {
    if (begin_position > end_position) {
        throw std::invalid_argument("begin_position must not exceed end_position");
    }
    return rank_before(index, value, end_position) -
           rank_before(index, value, begin_position);
}

}  // namespace codec
