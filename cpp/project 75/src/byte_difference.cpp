#include "codec/byte_difference.hpp"
#include <algorithm>
#include <stdexcept>

namespace byte_difference {
std::vector<std::uint8_t> subtract_sorted(
    const std::vector<std::uint8_t>& left,
    const std::vector<std::uint8_t>& right) {
    if (!std::is_sorted(left.begin(), left.end()) ||
        !std::is_sorted(right.begin(), right.end())) {
        throw std::invalid_argument("inputs must be sorted in nondecreasing order");
    }

    std::vector<std::uint8_t> result;
    result.reserve(left.size());
    auto a = left.begin();
    auto b = right.begin();

    while (a != left.end() && b != right.end()) {
        if (*a < *b) {
            result.push_back(*a);
            ++a;
        } else if (*b < *a) {
            ++b;
        } else {
            ++a;
            ++b;
        }
    }
    result.insert(result.end(), a, left.end());
    return result;
}
}
