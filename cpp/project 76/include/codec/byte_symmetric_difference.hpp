#pragma once
#include <cstdint>
#include <vector>

namespace byte_symmetric_difference {
// Returns the sorted multiset symmetric difference. For each byte, the
// output multiplicity is abs(count(left) - count(right)). Inputs must be sorted.
std::vector<std::uint8_t> symmetric_difference_sorted(
    const std::vector<std::uint8_t>& left,
    const std::vector<std::uint8_t>& right);
}
