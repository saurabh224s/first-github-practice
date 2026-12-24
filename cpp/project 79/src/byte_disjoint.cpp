#include "codec/byte_disjoint.hpp"
#include <algorithm>
#include <stdexcept>
#include <string>
namespace byte_disjoint {
namespace {
void require_sorted(const std::vector<std::uint8_t>& values, const char* name) {
    if (!std::is_sorted(values.begin(), values.end()))
        throw std::invalid_argument(std::string(name) + " must be sorted");
}
}
bool are_disjoint_sorted(const std::vector<std::uint8_t>& left,
                         const std::vector<std::uint8_t>& right) {
    require_sorted(left, "left");
    require_sorted(right, "right");
    std::size_t i = 0, j = 0;
    while (i < left.size() && j < right.size()) {
        if (left[i] == right[j]) return false;
        if (left[i] < right[j]) ++i;
        else ++j;
    }
    return true;
}
} // namespace byte_disjoint
