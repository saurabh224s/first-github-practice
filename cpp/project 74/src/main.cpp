#include "codec/byte_intersection.hpp"
#include <iomanip>
#include <iostream>
int main() {
    const auto common = byte_intersection::intersect_sorted({1, 2, 2, 3, 5, 8}, {2, 2, 4, 5, 9});
    std::cout << "intersection=";
    for (std::size_t i = 0; i < common.size(); ++i) {
        if (i != 0) std::cout << ' ';
        std::cout << std::uppercase << std::hex << std::setw(2) << std::setfill('0')
                  << static_cast<unsigned>(common[i]);
    }
    std::cout << '\n';
}
