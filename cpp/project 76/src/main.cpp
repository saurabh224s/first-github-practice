#include "codec/byte_symmetric_difference.hpp"
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> left{1, 2, 2, 3, 5, 8};
    const std::vector<std::uint8_t> right{2, 4, 5, 5};
    const auto result = byte_symmetric_difference::symmetric_difference_sorted(left, right);
    std::cout << "symmetric_difference=";
    for (const auto value : result) {
        std::cout << std::uppercase << std::hex << std::setw(2)
                  << std::setfill('0') << static_cast<unsigned>(value) << ' ';
    }
    std::cout << '\n';
}
