#include "codec/byte_positions.hpp"

namespace byte_positions {
PositionLists build(std::span<const std::uint8_t> values) {
    PositionLists index{};
    for (std::size_t position = 0; position < values.size(); ++position) {
        index[values[position]].push_back(position);
    }
    return index;
}

const std::vector<std::size_t>& find(const PositionLists& index,
                                     std::uint8_t value) noexcept {
    return index[value];
}
}  // namespace byte_positions
