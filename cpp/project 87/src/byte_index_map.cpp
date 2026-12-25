#include "codec/byte_index_map.hpp"

namespace byte_index_map {

Index build(std::span<const std::uint8_t> values) noexcept {
    Index index{};
    for (std::size_t position = 0; position < values.size(); ++position) {
        ByteStats& stats = index[values[position]];
        if (!stats.first_index.has_value()) {
            stats.first_index = position;
        }
        stats.last_index = position;
        ++stats.frequency;
    }
    return index;
}

} // namespace byte_index_map
