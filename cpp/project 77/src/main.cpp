#include "codec/byte_union.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> left{1, 2, 2, 3, 5, 8};
    const std::vector<std::uint8_t> right{2, 4, 5, 5};
    const auto result = byte_union::union_sorted(left, right);

    std::cout << "union=";
    for (const auto value : result) {
        std::cout << std::uppercase << std::hex << std::setfill('0')
                  << std::setw(2) << static_cast<unsigned int>(value) << ' ';
    }
    std::cout << '\n';
}
