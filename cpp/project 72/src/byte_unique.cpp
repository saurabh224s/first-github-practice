#include "codec/byte_unique.hpp"

#include <array>
#include <cstddef>

namespace byte_unique {

std::vector<std::uint8_t> preserve_first(
    const std::vector<std::uint8_t>& bytes) {
    std::array<bool, 256> seen{};
    std::vector<std::uint8_t> result;
    result.reserve(bytes.size());

    for (const std::uint8_t value : bytes) {
        const auto index = static_cast<std::size_t>(value);
        if (!seen[index]) {
            seen[index] = true;
            result.push_back(value);
        }
    }
    return result;
}

} // namespace byte_unique
