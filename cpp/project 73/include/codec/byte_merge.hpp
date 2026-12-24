#pragma once
#include <cstdint>
#include <vector>
namespace byte_merge {
// Merge two nondecreasing byte sequences. Equal values from both inputs are retained.
// Throws std::invalid_argument if either input is not sorted, or std::length_error
// if the combined result cannot fit in a vector.
std::vector<std::uint8_t> merge_sorted(const std::vector<std::uint8_t>& left,
                                       const std::vector<std::uint8_t>& right);
}
