#include "codec/byte_overlap.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> left{1, 2, 2, 3, 5, 8, 8};
    const std::vector<std::uint8_t> right{2, 2, 4, 5, 5, 9};
    std::cout << "distinct_common_values="
              << byte_overlap::count_distinct_common_sorted(left, right)
              << '\n';
}
