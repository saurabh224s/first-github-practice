#pragma once
#include <cstdint>
#include <vector>

namespace byte_unique {

// Return each distinct byte once, preserving its first-occurrence order.
[[nodiscard]] std::vector<std::uint8_t> preserve_first(
    const std::vector<std::uint8_t>& bytes);

} // namespace byte_unique
