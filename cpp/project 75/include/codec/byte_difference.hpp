#pragma once
#include <cstdint>
#include <vector>

namespace byte_difference {
// Returns the sorted multiset difference left - right. For each byte value,
// occurrences present in right cancel matching occurrences in left.
std::vector<std::uint8_t> subtract_sorted(
    const std::vector<std::uint8_t>& left,
    const std::vector<std::uint8_t>& right);
}
