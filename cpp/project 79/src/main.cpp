#include "codec/byte_disjoint.hpp"
#include <cstdint>
#include <iostream>
#include <vector>
int main() {
    const std::vector<std::uint8_t> left{1, 2, 4, 8};
    const std::vector<std::uint8_t> right{3, 5, 7, 9};
    std::cout << "disjoint="
              << (byte_disjoint::are_disjoint_sorted(left, right) ? "true" : "false")
              << '\n';
}
