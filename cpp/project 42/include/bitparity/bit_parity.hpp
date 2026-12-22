#pragma once

#include <cstdint>

namespace bitparity {

// Returns true when value contains an odd number of set bits.
[[nodiscard]] bool has_odd_parity(std::uint64_t value) noexcept;

// Returns the number of set bits modulo two (0 for even, 1 for odd).
[[nodiscard]] unsigned parity(std::uint64_t value) noexcept;

}  // namespace bitparity
