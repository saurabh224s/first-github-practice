#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

namespace byte_overlap {
// Counts distinct byte values present in both sorted sequences.
// Inputs must be sorted in nondecreasing order; neither input is modified.
std::size_t count_distinct_common_sorted(
    const std::vector<std::uint8_t>& left,
    const std::vector<std::uint8_t>& right);
} // namespace byte_overlap
