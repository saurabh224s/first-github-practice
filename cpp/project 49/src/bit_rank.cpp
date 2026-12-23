#include "bitrank/bit_rank.hpp"
#include <bit>
namespace bitrank {
std::optional<unsigned> rank_inclusive(std::uint64_t value, unsigned position) noexcept {
    if (position >= 64) return std::nullopt;
    const std::uint64_t mask = position == 63 ? ~std::uint64_t{0}
        : (std::uint64_t{1} << (position + 1)) - 1;
    return std::popcount(value & mask);
}
std::optional<unsigned> select(std::uint64_t value, unsigned ordinal) noexcept {
    if (ordinal >= static_cast<unsigned>(std::popcount(value))) return std::nullopt;
    while (ordinal-- > 0) value &= value - 1;
    return static_cast<unsigned>(std::countr_zero(value));
}
}
