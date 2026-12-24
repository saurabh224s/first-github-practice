#include "codec/byte_symmetric_difference.hpp"
#include <algorithm>
#include <stdexcept>

namespace byte_symmetric_difference {
std::vector<std::uint8_t> symmetric_difference_sorted(
    const std::vector<std::uint8_t>& left,
    const std::vector<std::uint8_t>& right) {
    if (!std::is_sorted(left.begin(), left.end()) ||
        !std::is_sorted(right.begin(), right.end())) {
        throw std::invalid_argument("inputs must be sorted in nondecreasing order");
    }

    std::vector<std::uint8_t> result;
    result.reserve(left.size() + right.size());
    auto a = left.begin();
    auto b = right.begin();
    while (a != left.end() && b != right.end()) {
        if (*a < *b) {
            result.push_back(*a++);
        } else if (*b < *a) {
            result.push_back(*b++);
        } else {
            const auto value = *a;
            auto a_end = a;
            auto b_end = b;
            while (a_end != left.end() && *a_end == value) ++a_end;
            while (b_end != right.end() && *b_end == value) ++b_end;
            const auto left_count = static_cast<std::size_t>(a_end - a);
            const auto right_count = static_cast<std::size_t>(b_end - b);
            const auto excess = left_count > right_count
                ? left_count - right_count : right_count - left_count;
            const auto& source = left_count > right_count ? left : right;
            const auto start = left_count > right_count ? a : b;
            for (std::size_t i = 0; i < excess; ++i) result.push_back(*start);
            a = a_end;
            b = b_end;
            (void)source;
        }
    }
    result.insert(result.end(), a, left.end());
    result.insert(result.end(), b, right.end());
    return result;
}
}
