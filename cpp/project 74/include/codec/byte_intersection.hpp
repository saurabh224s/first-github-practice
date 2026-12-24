#pragma once
#include <cstdint>
#include <vector>
namespace byte_intersection {
// Multiset intersection of two nondecreasing byte sequences. Duplicate counts
// in the result are the minimum counts present in the two inputs.
// Throws std::invalid_argument if either input is not sorted.
std::vector<std::uint8_t> intersect_sorted(const std::vector<std::uint8_t>& left,
                                           const std::vector<std::uint8_t>& right);
}
