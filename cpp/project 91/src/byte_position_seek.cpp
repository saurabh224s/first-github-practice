#include "codec/byte_position_seek.hpp"

#include <algorithm>
#include <iterator>

namespace codec {

std::optional<std::size_t> next_position(
    const BytePositionIndex& index,
    const std::uint8_t value,
    const std::size_t from_position) noexcept {
    const auto& matches = index.positions[value];
    const auto found = std::lower_bound(matches.begin(), matches.end(), from_position);
    if (found == matches.end()) {
        return std::nullopt;
    }
    return *found;
}

std::optional<std::size_t> previous_position(
    const BytePositionIndex& index,
    const std::uint8_t value,
    const std::size_t before_position) noexcept {
    const auto& matches = index.positions[value];
    const auto found = std::lower_bound(matches.begin(), matches.end(), before_position);
    if (found == matches.begin()) {
        return std::nullopt;
    }
    return *std::prev(found);
}

}  // namespace codec
