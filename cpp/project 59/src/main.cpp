#include "heap/byte_min_heap.hpp"

#include <cstdint>
#include <iostream>

int main() {
    byteheap::ByteMinHeap heap(8);
    for (const std::uint8_t value : {7, 2, 9, 1, 5}) {
        if (!heap.push(value)) {
            std::cerr << "heap is full\n";
            return 1;
        }
    }

    std::cout << "ascending:";
    std::uint8_t value = 0;
    while (heap.pop(value)) {
        std::cout << ' ' << static_cast<unsigned int>(value);
    }
    std::cout << "\nsize=" << heap.size()
              << " capacity=" << heap.capacity() << '\n';
}
