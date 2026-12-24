#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
namespace byte_frequency {
using Histogram = std::array<std::size_t, 256>;
// Counts every possible byte value; the input is not modified.
[[nodiscard]] Histogram count(const std::vector<std::uint8_t>& bytes);
}
