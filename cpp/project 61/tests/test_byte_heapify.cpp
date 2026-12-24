#include "heapify/byte_heapify.hpp"
#include <cstdlib>
#include <iostream>
#include <vector>
#define CHECK(x) do { if (!(x)) { std::cerr << "FAIL line " << __LINE__ << ": " #x "\n"; std::exit(1); } ++checks; } while (false)
int main() {
    int checks = 0;
    std::vector<unsigned char> a{7,2,9,1,5,8,3};
    heapify::build_heap(a, heapify::Order::min);
    CHECK(heapify::is_heap(a, heapify::Order::min));
    CHECK(a.front() == 1);
    CHECK(!heapify::is_heap(a, heapify::Order::max));
    heapify::build_heap(a, heapify::Order::max);
    CHECK(heapify::is_heap(a, heapify::Order::max));
    CHECK(a.front() == 9);
    std::vector<unsigned char> empty;
    heapify::build_heap(empty, heapify::Order::min);
    CHECK(heapify::is_heap(empty, heapify::Order::min));
    std::vector<unsigned char> one{42};
    heapify::build_heap(one, heapify::Order::max);
    CHECK(heapify::is_heap(one, heapify::Order::max));
    std::vector<unsigned char> sorted{1,2,3,4,5};
    CHECK(!heapify::is_heap(sorted, heapify::Order::max));
    heapify::build_heap(sorted, heapify::Order::max);
    CHECK(heapify::is_heap(sorted, heapify::Order::max));
    std::vector<unsigned char> equal{4,4,4,4};
    heapify::build_heap(equal, heapify::Order::min);
    CHECK(heapify::is_heap(equal, heapify::Order::min));
    std::cout << checks << " checks passed\n";
}
