#include "deque/byte_deque.hpp"
#include <stdexcept>
namespace bytedeque {
ByteDeque::ByteDeque(std::size_t capacity) : data_(capacity) {
 if (capacity == 0) throw std::invalid_argument("capacity must be positive");
}
std::size_t ByteDeque::capacity() const noexcept { return data_.size(); }
std::size_t ByteDeque::size() const noexcept { return size_; }
bool ByteDeque::empty() const noexcept { return size_ == 0; }
bool ByteDeque::full() const noexcept { return size_ == data_.size(); }
bool ByteDeque::push_front(std::uint8_t value) noexcept {
 if (full()) return false;
 head_ = (head_ + data_.size() - 1) % data_.size();
 data_[head_] = value;
 if (size_ == 0) tail_ = (head_ + 1) % data_.size();
 ++size_;
 return true;
}
bool ByteDeque::push_back(std::uint8_t value) noexcept {
 if (full()) return false;
 data_[tail_] = value;
 tail_ = (tail_ + 1) % data_.size();
 ++size_;
 return true;
}
bool ByteDeque::pop_front(std::uint8_t& value) noexcept {
 if (empty()) return false;
 value = data_[head_];
 head_ = (head_ + 1) % data_.size();
 --size_;
 if (size_ == 0) tail_ = head_;
 return true;
}
bool ByteDeque::pop_back(std::uint8_t& value) noexcept {
 if (empty()) return false;
 tail_ = (tail_ + data_.size() - 1) % data_.size();
 value = data_[tail_];
 --size_;
 if (size_ == 0) head_ = tail_;
 return true;
}
void ByteDeque::clear() noexcept { head_ = tail_ = size_ = 0; }
}
