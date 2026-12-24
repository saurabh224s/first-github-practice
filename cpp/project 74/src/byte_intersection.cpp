#include "codec/byte_intersection.hpp"
#include <algorithm>
#include <stdexcept>
namespace byte_intersection {
std::vector<std::uint8_t> intersect_sorted(const std::vector<std::uint8_t>& left,
                                           const std::vector<std::uint8_t>& right) {
    if (!std::is_sorted(left.begin(), left.end()) ||
        !std::is_sorted(right.begin(), right.end())) {
        throw std::invalid_argument("inputs must be sorted in nondecreasing order");
    }
    std::vector<std::uint8_t> result;
    result.reserve(std::min(left.size(), right.size()));
    auto a = left.begin();
    auto b = right.begin();
    while (a != left.end() && b != right.end()) {
        if (*a < *b) {
            ++a;
        } else if (*b < *a) {
            ++b;
        } else {
            result.push_back(*a);
            ++a;
            ++b;
        }
    }
    return result;
}
}
