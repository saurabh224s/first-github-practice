#pragma once
#include <cstdint>
#include <vector>
namespace byte_disjoint {
bool are_disjoint_sorted(const std::vector<std::uint8_t>& left,
                         const std::vector<std::uint8_t>& right);
} // namespace byte_disjoint
