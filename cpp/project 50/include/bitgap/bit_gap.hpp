#pragma once
#include <cstdint>
namespace bitgap {
// Returns the longest run of zero bits bounded by set bits in a uint64_t.
[[nodiscard]] unsigned longest_binary_gap(std::uint64_t value) noexcept;
}
