#include "bithamming/hamming.hpp"

#include <bit>

namespace bithamming {

std::uint32_t distance(const std::uint64_t lhs, const std::uint64_t rhs) noexcept {
    return static_cast<std::uint32_t>(std::popcount(lhs ^ rhs));
}

} // namespace bithamming
