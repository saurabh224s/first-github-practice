#include "codec/byte_lower_bound.hpp"

#include <algorithm>
#include <stdexcept>

namespace byte_lower_bound {
std::size_t find(std::span<const std::uint8_t> values, std::uint8_t target) {
    if (!std::is_sorted(values.begin(), values.end())) {
        throw std::invalid_argument("byte sequence must be sorted in nondecreasing order");
    }
    return static_cast<std::size_t>(std::lower_bound(values.begin(), values.end(), target) - values.begin());
}
}
