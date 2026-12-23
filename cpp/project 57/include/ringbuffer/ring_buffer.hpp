#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
namespace ringbuffer {
class RingBuffer {
public:
 explicit RingBuffer(std::size_t capacity);
 [[nodiscard]] std::size_t capacity() const noexcept;
 [[nodiscard]] std::size_t size() const noexcept;
 [[nodiscard]] bool empty() const noexcept;
 [[nodiscard]] bool full() const noexcept;
 bool push(std::uint8_t value) noexcept;
 bool pop(std::uint8_t& value) noexcept;
 void clear() noexcept;
private:
 std::vector<std::uint8_t> data_;
 std::size_t head_{0};
 std::size_t tail_{0};
 std::size_t size_{0};
};
}
