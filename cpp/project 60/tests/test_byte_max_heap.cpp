#include "heap/byte_max_heap.hpp"
#include <iostream>
#include <stdexcept>
#define CHECK(x) do { if (!(x)) { std::cerr << "FAIL line " << __LINE__ << ": " #x "\n"; return 1; } } while(false)
int main() {
 using byteheap::ByteMaxHeap;
 bool rejected=false; try { ByteMaxHeap bad(0); } catch(const std::invalid_argument&) { rejected=true; }
 CHECK(rejected);
 ByteMaxHeap h(3); unsigned char out=99;
 CHECK(h.empty() && !h.full() && h.size()==0);
 CHECK(!h.peek(out) && out==99); CHECK(!h.pop(out) && out==99);
 CHECK(h.push(4) && h.push(9) && h.push(2));
 CHECK(h.full() && !h.push(7)); CHECK(h.peek(out) && out==9);
 CHECK(h.pop(out) && out==9); CHECK(h.pop(out) && out==4);
 CHECK(h.push(8)); CHECK(h.pop(out) && out==8); CHECK(h.pop(out) && out==2);
 CHECK(h.empty()); CHECK(h.push(1)); h.clear();
 CHECK(h.empty() && !h.pop(out) && out==2);
 std::cout << "16 checks passed\n";
}