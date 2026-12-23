#include "deque/byte_deque.hpp"
#include <iostream>
int main() {
 bytedeque::ByteDeque values(5);
 values.push_back(20); values.push_back(30);
 values.push_front(10); values.push_back(40);
 std::uint8_t value{};
 std::cout << "front-pop:";
 while (values.pop_front(value)) std::cout << ' ' << static_cast<unsigned>(value);
 values.push_back(7); values.push_back(8); values.push_front(6);
 std::cout << "\nback-pop:";
 while (values.pop_back(value)) std::cout << ' ' << static_cast<unsigned>(value);
 std::cout << "\nsize=" << values.size() << " capacity=" << values.capacity() << '\n';
 return 0;
}
