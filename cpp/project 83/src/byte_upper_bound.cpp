#include "codec/byte_upper_bound.hpp"

#include <algorithm>
#include <stdexcept>

namespace byte_upper_bound {

std::size_t find(std::span<const std::uint8_t> values, std::uint8_t target) {
    if (!std::is_sorted(values.begin(), values.end())) {
        throw std::invalid_argument("values must be sorted");
    }
    const auto position = std::upper_bound(values.begin(), values.end(), target);
    return static_cast<std::size_t>(position - values.begin());
}

} // namespace byte_upper_bound
