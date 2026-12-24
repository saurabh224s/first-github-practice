#include "stats/byte_entropy.hpp"

#include <array>
#include <cmath>
#include <cstddef>

namespace byte_entropy {
double bits_per_byte(const std::vector<std::uint8_t>& bytes) {
    if (bytes.empty()) {
        return 0.0;
    }

    std::array<std::size_t, 256> frequencies{};
    for (const std::uint8_t value : bytes) {
        ++frequencies[value];
    }

    const double total = static_cast<double>(bytes.size());
    double entropy = 0.0;
    for (const std::size_t frequency : frequencies) {
        if (frequency == 0) {
            continue;
        }
        const double probability = static_cast<double>(frequency) / total;
        entropy -= probability * std::log2(probability);
    }
    return entropy;
}
}
