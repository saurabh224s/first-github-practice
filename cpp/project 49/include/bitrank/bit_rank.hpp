#pragma once
#include <cstdint>
#include <optional>
namespace bitrank {
// Count set bits at positions 0..position (inclusive). Positions must be < 64.
std::optional<unsigned> rank_inclusive(std::uint64_t value, unsigned position) noexcept;
// Return the zero-based position of the ordinal-th set bit (ordinal 0 means first).
std::optional<unsigned> select(std::uint64_t value, unsigned ordinal) noexcept;
}
