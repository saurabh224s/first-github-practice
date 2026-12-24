#include "codec/byte_union.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>

namespace byte_union {

std::vector<std::uint8_t> union_sorted(
    const std::vector<std::uint8_t>& left,
    const std::vector<std::uint8_t>& right) {
    if (!std::is_sorted(left.begin(), left.end()) ||
        !std::is_sorted(right.begin(), right.end())) {
        throw std::invalid_argument("inputs must be sorted in nondecreasing order");
    }

    std::vector<std::uint8_t> result;
    auto a = left.begin();
    auto b = right.begin();

    while (a != left.end() || b != right.end()) {
        if (b == right.end() || (a != left.end() && *a < *b)) {
            const auto value = *a;
            do { result.push_back(*a++); } while (a != left.end() && *a == value);
            continue;
        }
        if (a == left.end() || *b < *a) {
            const auto value = *b;
            do { result.push_back(*b++); } while (b != right.end() && *b == value);
            continue;
        }

        const auto value = *a;
        auto a_end = a;
        auto b_end = b;
        while (a_end != left.end() && *a_end == value) {
            ++a_end;
        }
        while (b_end != right.end() && *b_end == value) {
            ++b_end;
        }
        const auto left_count = static_cast<std::size_t>(a_end - a);
        const auto right_count = static_cast<std::size_t>(b_end - b);
        const auto count = std::max(left_count, right_count);
        for (std::size_t i = 0; i < count; ++i) {
            result.push_back(value);
        }
        a = a_end;
        b = b_end;
    }
    return result;
}

} // namespace byte_union
