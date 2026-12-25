#pragma once

#include "codec/byte_position_select.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

namespace codec {

// Counts each byte value at original input positions in [begin, end).
// Invalid, empty, or reversed windows produce an all-zero histogram.
[[nodiscard]] std::array<std::size_t, 256> byte_frequency_in_window(
    const BytePositionIndex& index,
    std::size_t begin,
    std::size_t end);

}  // namespace codec
