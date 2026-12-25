#include "codec/byte_position_select.hpp"

namespace codec {

BytePositionIndex build_position_index(
    const std::span<const std::uint8_t> input) {
    BytePositionIndex index;
    for (std::size_t position = 0; position < input.size(); ++position) {
        index.positions[input[position]].push_back(position);
    }
    return index;
}

std::optional<std::size_t> select_position(
    const BytePositionIndex& index,
    const std::uint8_t value,
    const std::size_t occurrence) noexcept {
    const auto& matches = index.positions[value];
    if (occurrence >= matches.size()) {
        return std::nullopt;
    }
    return matches[occurrence];
}

}  // namespace codec
