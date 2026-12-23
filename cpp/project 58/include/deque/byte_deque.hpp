#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
namespace bytedeque {
class ByteDeque {
public:
 explicit ByteDeque(std::size_t capacity);
 [[nodiscard]] std::size_t capacity() const noexcept;
 [[nodiscard]] std::size_t size() const noexcept;
 [[nodiscard]] bool empty() const noexcept;
 [[nodiscard]] bool full() const noexcept;
 bool push_front(std::uint8_t value) noexcept;
 bool push_back(std::uint8_t value) noexcept;
 bool pop_front(std::uint8_t& value) noexcept;
 bool pop_back(std::uint8_t& value) noexcept;
 void clear() noexcept;
private:
 std::vector<std::uint8_t> data_;
 std::size_t head_{0}, tail_{0}, size_{0};
};
}
