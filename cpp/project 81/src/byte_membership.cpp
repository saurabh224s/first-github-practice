#include "codec/byte_membership.hpp"
#include <algorithm>
#include <stdexcept>
namespace byte_membership {
bool contains_sorted(std::span<const std::uint8_t> values, std::uint8_t value) {
    if (!std::is_sorted(values.begin(), values.end())) {
        throw std::invalid_argument("input byte sequence must be sorted");
    }
    return std::binary_search(values.begin(), values.end(), value);
}
}
