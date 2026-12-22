#pragma once

#include <cstdint>

namespace bithamming {

// Returns the number of bit positions that differ between two 64-bit values.
[[nodiscard]] std::uint32_t distance(std::uint64_t lhs, std::uint64_t rhs) noexcept;

} // namespace bithamming
