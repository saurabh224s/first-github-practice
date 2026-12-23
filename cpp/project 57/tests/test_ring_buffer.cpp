#include "ringbuffer/ring_buffer.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#define CHECK(x) do { if (!(x)) { std::cerr << "FAIL line " << __LINE__ << ": " #x "\n"; return 1; } ++checks; } while(false)
int main() {
 int checks = 0;
 try { ringbuffer::RingBuffer invalid(0); (void)invalid; return 1; }
 catch (const std::invalid_argument&) { ++checks; }
 ringbuffer::RingBuffer q(3);
 CHECK(q.capacity() == 3); CHECK(q.empty()); CHECK(!q.full());
 std::uint8_t out = 99; CHECK(!q.pop(out)); CHECK(out == 99);
 CHECK(q.push(1)); CHECK(q.push(2)); CHECK(q.push(3)); CHECK(q.full());
 CHECK(!q.push(4)); CHECK(q.size() == 3);
 CHECK(q.pop(out)); CHECK(out == 1); CHECK(q.push(4));
 CHECK(q.pop(out)); CHECK(out == 2); CHECK(q.pop(out)); CHECK(out == 3);
 CHECK(q.pop(out)); CHECK(out == 4); CHECK(q.empty());
 CHECK(q.push(8)); q.clear(); CHECK(q.empty()); CHECK(q.size() == 0);
 CHECK(q.push(9)); CHECK(q.pop(out)); CHECK(out == 9);
 std::cout << checks << " checks passed\n";
 return 0;
}
