#include "heapify/byte_heapify.hpp"
#include <iostream>
#include <vector>
int main() {
    std::vector<unsigned char> values{7, 2, 9, 1, 5, 8, 3};
    heapify::build_heap(values, heapify::Order::min);
    std::cout << "min-heap:";
    for (auto value : values) std::cout << ' ' << static_cast<unsigned>(value);
    std::cout << "\nvalid=" << (heapify::is_heap(values, heapify::Order::min) ? "yes" : "no") << '\n';
}
