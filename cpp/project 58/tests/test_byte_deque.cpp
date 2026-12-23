#include "deque/byte_deque.hpp"
#include <iostream>
#include <stdexcept>
#define CHECK(x) do { if (!(x)) { std::cerr << "FAIL line " << __LINE__ << ": " #x "\n"; return 1; } ++checks; } while (false)
int main() {
 int checks = 0;
 try { bytedeque::ByteDeque invalid(0); (void)invalid; return 1; }
 catch (const std::invalid_argument&) { ++checks; }
 bytedeque::ByteDeque q(4);
 CHECK(q.capacity() == 4); CHECK(q.empty()); CHECK(!q.full());
 std::uint8_t out = 99; CHECK(!q.pop_front(out)); CHECK(out == 99);
 CHECK(!q.pop_back(out)); CHECK(out == 99);
 CHECK(q.push_back(2)); CHECK(q.push_front(1)); CHECK(q.push_back(3));
 CHECK(q.push_front(0)); CHECK(q.full()); CHECK(!q.push_back(4));
 CHECK(q.pop_front(out)); CHECK(out == 0); CHECK(q.pop_back(out)); CHECK(out == 3);
 CHECK(q.push_back(4)); CHECK(q.push_front(9)); CHECK(q.full());
 CHECK(q.pop_back(out)); CHECK(out == 4); CHECK(q.pop_front(out)); CHECK(out == 9);
 CHECK(q.pop_front(out)); CHECK(out == 1); CHECK(q.pop_back(out)); CHECK(out == 2);
 CHECK(q.empty()); CHECK(!q.pop_front(out)); CHECK(out == 2);
 CHECK(q.push_back(7)); CHECK(q.push_back(8)); q.clear(); CHECK(q.empty());
 CHECK(q.push_front(6)); CHECK(q.pop_back(out)); CHECK(out == 6);
 std::cout << checks << " checks passed\n";
 return 0;
}
