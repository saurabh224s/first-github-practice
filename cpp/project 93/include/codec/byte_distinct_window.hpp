#pragma once

#include "codec/byte_position_select.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace codec {

// Returns distinct byte values present at original input offsets in [begin, end).
// Values are returned in ascending numeric order. Empty/reversed windows return empty.
[[nodiscard]] std::vector<std::uint8_t> distinct_bytes_in_window(
    const BytePositionIndex& index,
    std::size_t begin,
    std::size_t end);

}  // namespace codec
