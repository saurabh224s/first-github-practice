#include "codec/byte_binary_search.hpp"

#include <algorithm>
#include <stdexcept>

namespace byte_binary_search {

std::optional<std::size_t> find_first(
    std::span<const std::uint8_t> values, std::uint8_t target) {
    if (!std::is_sorted(values.begin(), values.end())) {
        throw std::invalid_argument("values must be sorted");
    }

    const auto found = std::lower_bound(values.begin(), values.end(), target);
    if (found == values.end() || *found != target) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(found - values.begin());
}

} // namespace byte_binary_search
