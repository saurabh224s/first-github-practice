#include "sort/byte_heap_sort.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::vector<std::uint8_t> values{7, 2, 9, 1, 5, 2};
    byte_heap_sort::sort(values);
    std::cout << "ascending:";
    for (const auto value : values) std::cout << ' ' << static_cast<unsigned>(value);
    std::cout << std::endl;

    byte_heap_sort::sort(values, byte_heap_sort::Order::descending);
    std::cout << "descending:";
    for (const auto value : values) std::cout << ' ' << static_cast<unsigned>(value);
    std::cout << std::endl;
}
