#include "select/byte_top_k.hpp"
#include <iostream>
#include <vector>
int main() {
    const auto result = byte_top_k::largest({7, 2, 9, 1, 9, 4}, 3);
    std::cout << "largest: ";
    for (const auto value : result) std::cout << static_cast<unsigned>(value) << ' ';
    std::cout << '\n';
}
