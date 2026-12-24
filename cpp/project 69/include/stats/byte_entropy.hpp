#pragma once
#include <cstdint>
#include <vector>

namespace byte_entropy {
// Returns Shannon entropy in bits per byte. Empty and constant inputs have zero entropy.
[[nodiscard]] double bits_per_byte(const std::vector<std::uint8_t>& bytes);
}
