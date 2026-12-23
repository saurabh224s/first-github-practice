#include "ringbuffer/ring_buffer.hpp"
#include <stdexcept>
namespace ringbuffer {
RingBuffer::RingBuffer(std::size_t capacity) : data_(capacity) {
 if (capacity == 0) throw std::invalid_argument("capacity must be positive");
}
std::size_t RingBuffer::capacity() const noexcept { return data_.size(); }
std::size_t RingBuffer::size() const noexcept { return size_; }
bool RingBuffer::empty() const noexcept { return size_ == 0; }
bool RingBuffer::full() const noexcept { return size_ == data_.size(); }
bool RingBuffer::push(std::uint8_t value) noexcept {
 if (full()) return false;
 data_[tail_] = value;
 tail_ = (tail_ + 1) % data_.size();
 ++size_;
 return true;
}
bool RingBuffer::pop(std::uint8_t& value) noexcept {
 if (empty()) return false;
 value = data_[head_];
 head_ = (head_ + 1) % data_.size();
 --size_;
 return true;
}
void RingBuffer::clear() noexcept { head_ = tail_ = size_ = 0; }
}
