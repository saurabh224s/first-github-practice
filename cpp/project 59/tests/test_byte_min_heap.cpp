#include "heap/byte_min_heap.hpp"

#include <cstdint>
#include <iostream>
#include <stdexcept>

#define CHECK(expr) do { if (!(expr)) { std::cerr << "FAIL line " << __LINE__ << ": " #expr "\n"; return 1; } ++checks; } while (false)

int main() {
    int checks = 0;
    try {
        byteheap::ByteMinHeap invalid(0);
        (void)invalid;
        return 1;
    } catch (const std::invalid_argument&) {
        ++checks;
    }

    byteheap::ByteMinHeap heap(5);
    CHECK(heap.capacity() == 5);
    CHECK(heap.empty());
    std::uint8_t out = 99;
    CHECK(!heap.peek(out));
    CHECK(out == 99);
    CHECK(!heap.pop(out));
    CHECK(out == 99);

    CHECK(heap.push(7));
    CHECK(heap.push(2));
    CHECK(heap.push(9));
    CHECK(heap.push(1));
    CHECK(heap.push(5));
    CHECK(heap.full());
    CHECK(!heap.push(0));
    CHECK(heap.peek(out));
    CHECK(out == 1);

    const std::uint8_t expected[] = {1, 2, 5, 7, 9};
    for (const auto item : expected) {
        CHECK(heap.pop(out));
        CHECK(out == item);
    }
    CHECK(heap.empty());
    CHECK(!heap.pop(out));
    CHECK(out == 9);

    CHECK(heap.push(255));
    CHECK(heap.push(0));
    CHECK(heap.pop(out));
    CHECK(out == 0);
    heap.clear();
    CHECK(heap.empty());
    CHECK(heap.size() == 0);

    std::cout << checks << " checks passed\n";
    return 0;
}
