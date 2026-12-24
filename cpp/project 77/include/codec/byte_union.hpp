#pragma once

#include <cstdint>
#include <vector>

namespace byte_union {

// Returns the sorted multiset union: each byte appears as many times as its
// maximum frequency in either input. Both inputs must be sorted ascending.
[[nodiscard]] std::vector<std::uint8_t> union_sorted(
    const std::vector<std::uint8_t>& left,
    const std::vector<std::uint8_t>& right);

} // namespace byte_union
