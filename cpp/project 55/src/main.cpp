#include "bitvector/bit_vector.hpp"
#include <iostream>

int main() {
    bitvector::BitVector bits(130);
    bits.set(0);
    bits.set(64);
    bits.set(129);
    std::cout << "size=" << bits.size() << " count=" << bits.count() << "\n";
    std::cout << "set indices:";
    for (auto index = bits.find_first(); index; index = bits.find_next(*index))
        std::cout << ' ' << *index;
    std::cout << "\n";
    bits.flip(64);
    std::cout << "after flip count=" << bits.count() << "\n";
}
