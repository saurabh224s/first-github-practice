#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace byteheap {

class ByteMinHeap {
public:
    explicit ByteMinHeap(std::size_t capacity);

    [[nodiscard]] bool push(std::uint8_t value);
    [[nodiscard]] bool peek(std::uint8_t& value) const noexcept;
    [[nodiscard]] bool pop(std::uint8_t& value) noexcept;
    void clear() noexcept;

    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] std::size_t capacity() const noexcept;
    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] bool full() const noexcept;

private:
    std::size_t capacity_;
    std::vector<std::uint8_t> values_;
};

} // namespace byteheap
