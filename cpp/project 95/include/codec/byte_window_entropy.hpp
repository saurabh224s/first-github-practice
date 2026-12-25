#pragma once

#include "codec/byte_position_select.hpp"

#include <cstddef>

namespace codec {

// Returns Shannon entropy (bits per byte) for the original-input window
// [begin, end). Empty, reversed, and wholly out-of-range windows return 0.
[[nodiscard]] double byte_entropy_in_window(
    const BytePositionIndex& index,
    std::size_t begin,
    std::size_t end);

}  // namespace codec
