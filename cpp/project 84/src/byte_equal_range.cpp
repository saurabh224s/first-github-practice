#include "codec/byte_equal_range.hpp"

#include <algorithm>
#include <stdexcept>

namespace byte_equal_range {

Range find(std::span<const std::uint8_t> values, std::uint8_t target) {
    if (!std::is_sorted(values.begin(), values.end())) {
        throw std::invalid_argument("values must be sorted");
    }

    const auto first = std::lower_bound(values.begin(), values.end(), target);
    const auto last = std::upper_bound(first, values.end(), target);
    return {
        static_cast<std::size_t>(first - values.begin()),
        static_cast<std::size_t>(last - values.begin())
    };
}

} // namespace byte_equal_range
