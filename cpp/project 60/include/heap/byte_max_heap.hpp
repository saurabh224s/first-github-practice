#pragma once
#include <cstddef>
#include <vector>
namespace byteheap {
class ByteMaxHeap {
public:
 explicit ByteMaxHeap(std::size_t capacity);
 bool push(unsigned char value);
 bool peek(unsigned char& value) const noexcept;
 bool pop(unsigned char& value) noexcept;
 void clear() noexcept;
 std::size_t size() const noexcept;
 std::size_t capacity() const noexcept;
 bool empty() const noexcept;
 bool full() const noexcept;
private:
 std::size_t capacity_;
 std::vector<unsigned char> values_;
};
}