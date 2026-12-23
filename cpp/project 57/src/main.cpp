#include "ringbuffer/ring_buffer.hpp"
#include <iomanip>
#include <iostream>
int main() {
 ringbuffer::RingBuffer queue(4);
 for (unsigned value : {10U, 20U, 30U}) queue.push(static_cast<std::uint8_t>(value));
 std::uint8_t value{};
 std::cout << "FIFO:";
 while (queue.pop(value)) std::cout << ' ' << static_cast<unsigned>(value);
 std::cout << "\nsize=" << queue.size() << " capacity=" << queue.capacity() << '\n';
 return 0;
}
