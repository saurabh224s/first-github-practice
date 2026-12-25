#pragma once

#include "codec/byte_position_select.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace codec {

struct ByteWindowMode {
    // All most-frequent byte values, in ascending unsigned-byte order.
    // Empty when the selected window contains no bytes.
    std::vector<std::uint8_t> values;
    std::size_t frequency{0};
};

// Finds every byte value tied for the highest frequency in [begin, end).
// Empty, reversed, or wholly out-of-range windows return an empty result.
// An end beyond the input safely includes all available positions.
[[nodiscard]] ByteWindowMode byte_mode_in_window(
    const BytePositionIndex& index,
    std::size_t begin,
    std::size_t end);

}  // namespace codec
