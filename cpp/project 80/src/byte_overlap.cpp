#include "codec/byte_overlap.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>

namespace byte_overlap {
namespace {
void require_sorted(const std::vector<std::uint8_t>& values, const char* name) {
    if (!std::is_sorted(values.begin(), values.end())) {
        throw std::invalid_argument(std::string(name) + " must be sorted");
    }
}
void skip_run(const std::vector<std::uint8_t>& values, std::size_t& index) {
    const auto value = values[index];
    do {
        ++index;
    } while (index < values.size() && values[index] == value);
}
} // namespace

std::size_t count_distinct_common_sorted(
    const std::vector<std::uint8_t>& left,
    const std::vector<std::uint8_t>& right) {
    require_sorted(left, "left");
    require_sorted(right, "right");
    std::size_t i = 0, j = 0, common = 0;
    while (i < left.size() && j < right.size()) {
        if (left[i] < right[j]) {
            skip_run(left, i);
        } else if (right[j] < left[i]) {
            skip_run(right, j);
        } else {
            ++common;
            skip_run(left, i);
            skip_run(right, j);
        }
    }
    return common;
}
} // namespace byte_overlap
