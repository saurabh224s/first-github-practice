#pragma once

#include <cstdint>
#include <optional>
#include <vector>

namespace byte_quartiles {

struct Quartiles {
    std::uint8_t q1;
    std::uint8_t median;
    std::uint8_t q3;
};

// Uses the nearest-rank definition at 25, 50, and 75 percent.
// Returns nullopt for an empty collection; the input is never modified.
[[nodiscard]] std::optional<Quartiles> summarize(
    const std::vector<std::uint8_t>& values);

}  // namespace byte_quartiles
