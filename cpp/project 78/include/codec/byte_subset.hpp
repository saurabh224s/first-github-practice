#pragma once

#include <cstdint>
#include <vector>

namespace byte_subset {

// Returns true when every occurrence in candidate is present in sorted_values.
// Both inputs must be sorted in nondecreasing order. Duplicate counts matter.
bool is_subset_sorted(const std::vector<std::uint8_t>& candidate,
                      const std::vector<std::uint8_t>& sorted_values);

} // namespace byte_subset
