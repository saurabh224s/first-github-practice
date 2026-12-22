#pragma once

#include <cstdint>

namespace bitrotate {

[[nodiscard]] constexpr std::uint64_t rotate_left(std::uint64_t value,
                                                   unsigned int count) noexcept {
    const unsigned int shift = count % 64U;
    if (shift == 0U) {
        return value;
    }
    return (value << shift) | (value >> (64U - shift));
}

[[nodiscard]] constexpr std::uint64_t rotate_right(std::uint64_t value,
                                                    unsigned int count) noexcept {
    const unsigned int shift = count % 64U;
    if (shift == 0U) {
        return value;
    }
    return (value >> shift) | (value << (64U - shift));
}

[[nodiscard]] std::uint64_t reverse_bits(std::uint64_t value) noexcept;
[[nodiscard]] std::uint64_t byte_swap(std::uint64_t value) noexcept;

} // namespace bitrotate
