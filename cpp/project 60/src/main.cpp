#include "heap/byte_max_heap.hpp"
#include <iostream>
int main() {
 byteheap::ByteMaxHeap heap(8);
 for (unsigned char v : {10,40,20,30}) heap.push(v);
 unsigned char value{};
 std::cout << "descending:";
 while (heap.pop(value)) std::cout << ' ' << static_cast<unsigned int>(value);
 std::cout << "\nsize=" << heap.size() << " capacity=" << heap.capacity() << '\n';
}