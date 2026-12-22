#include "bitscankit/bit_scan.hpp"
#include <bit>
namespace bitscankit {
std::optional<unsigned> first_set_bit(std::uint64_t value) noexcept {
    if (value == 0U) return std::nullopt;
    return static_cast<unsigned>(std::countr_zero(value));
}
std::optional<unsigned> first_clear_bit(std::uint64_t value) noexcept {
    const auto inverted = ~value;
    if (inverted == 0U) return std::nullopt;
    return static_cast<unsigned>(std::countr_zero(inverted));
}
std::vector<unsigned> set_bit_positions(std::uint64_t value) {
    std::vector<unsigned> positions;
    while (value != 0U) {
        const auto position = static_cast<unsigned>(std::countr_zero(value));
        positions.push_back(position);
        value &= value - 1U;
    }
    return positions;
}
}
