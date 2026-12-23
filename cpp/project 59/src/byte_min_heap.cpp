#include "heap/byte_min_heap.hpp"

#include <algorithm>
#include <functional>
#include <stdexcept>

namespace byteheap {

ByteMinHeap::ByteMinHeap(const std::size_t capacity) : capacity_(capacity) {
    if (capacity == 0) {
        throw std::invalid_argument("heap capacity must be greater than zero");
    }
    values_.reserve(capacity);
}

bool ByteMinHeap::push(const std::uint8_t value) {
    if (full()) {
        return false;
    }
    values_.push_back(value);
    std::push_heap(values_.begin(), values_.end(), std::greater<>{});
    return true;
}

bool ByteMinHeap::peek(std::uint8_t& value) const noexcept {
    if (empty()) {
        return false;
    }
    value = values_.front();
    return true;
}

bool ByteMinHeap::pop(std::uint8_t& value) noexcept {
    if (empty()) {
        return false;
    }
    std::pop_heap(values_.begin(), values_.end(), std::greater<>{});
    value = values_.back();
    values_.pop_back();
    return true;
}

void ByteMinHeap::clear() noexcept { values_.clear(); }
std::size_t ByteMinHeap::size() const noexcept { return values_.size(); }
std::size_t ByteMinHeap::capacity() const noexcept { return capacity_; }
bool ByteMinHeap::empty() const noexcept { return values_.empty(); }
bool ByteMinHeap::full() const noexcept { return values_.size() == capacity_; }

} // namespace byteheap
