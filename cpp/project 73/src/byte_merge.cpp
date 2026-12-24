#include "codec/byte_merge.hpp"
#include <algorithm>
#include <stdexcept>
namespace byte_merge {
std::vector<std::uint8_t> merge_sorted(const std::vector<std::uint8_t>& left,
                                       const std::vector<std::uint8_t>& right) {
    if (!std::is_sorted(left.begin(), left.end()) ||
        !std::is_sorted(right.begin(), right.end())) {
        throw std::invalid_argument("inputs must be sorted in nondecreasing order");
    }
    std::vector<std::uint8_t> result;
    if (right.size() > result.max_size() - left.size()) {
        throw std::length_error("combined input is too large for the result vector");
    }
    result.reserve(left.size() + right.size());
    auto a = left.begin();
    auto b = right.begin();
    while (a != left.end() && b != right.end()) {
        if (*a <= *b) result.push_back(*a++);
        else result.push_back(*b++);
    }
    result.insert(result.end(), a, left.end());
    result.insert(result.end(), b, right.end());
    return result;
}
}
