#include "codec/byte_merge.hpp"
#include <iomanip>
#include <iostream>
#include <vector>
// Deterministic sample for the ByteMerge CI smoke test.
int main() {
    const std::vector<std::uint8_t> left{1, 3, 3, 9};
    const std::vector<std::uint8_t> right{2, 3, 7, 255};
    const auto merged = byte_merge::merge_sorted(left, right);
    std::cout << "merged=";
    for (std::size_t i = 0; i < merged.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << std::uppercase << std::hex << std::setw(2) << std::setfill('0')
                  << static_cast<unsigned>(merged[i]);
    }
    std::cout << '\n';
}
