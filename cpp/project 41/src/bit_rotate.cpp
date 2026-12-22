#include "bitrotate/bit_rotate.hpp"

namespace bitrotate {

std::uint64_t reverse_bits(std::uint64_t value) noexcept {
    std::uint64_t result = 0;
    for (unsigned int i = 0; i < 64U; ++i) {
        result = (result << 1U) | (value & 1U);
        value >>= 1U;
    }
    return result;
}

std::uint64_t byte_swap(std::uint64_t value) noexcept {
    std::uint64_t result = 0;
    for (unsigned int i = 0; i < 8U; ++i) {
        result = (result << 8U) | (value & 0xffU);
        value >>= 8U;
    }
    return result;
}

} // namespace bitrotate
