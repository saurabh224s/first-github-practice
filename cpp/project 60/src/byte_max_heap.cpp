#include "heap/byte_max_heap.hpp"
#include <algorithm>
#include <stdexcept>
namespace byteheap {
ByteMaxHeap::ByteMaxHeap(std::size_t capacity) : capacity_(capacity) {
 if (capacity == 0) throw std::invalid_argument("capacity must be positive");
 values_.reserve(capacity);
}
bool ByteMaxHeap::push(unsigned char value) {
 if (full()) return false;
 values_.push_back(value);
 std::push_heap(values_.begin(), values_.end());
 return true;
}
bool ByteMaxHeap::peek(unsigned char& value) const noexcept {
 if (empty()) return false;
 value = values_.front(); return true;
}
bool ByteMaxHeap::pop(unsigned char& value) noexcept {
 if (empty()) return false;
 std::pop_heap(values_.begin(), values_.end());
 value = values_.back(); values_.pop_back(); return true;
}
void ByteMaxHeap::clear() noexcept { values_.clear(); }
std::size_t ByteMaxHeap::size() const noexcept { return values_.size(); }
std::size_t ByteMaxHeap::capacity() const noexcept { return capacity_; }
bool ByteMaxHeap::empty() const noexcept { return values_.empty(); }
bool ByteMaxHeap::full() const noexcept { return size() == capacity_; }
}