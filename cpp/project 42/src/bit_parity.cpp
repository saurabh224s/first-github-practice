#include "bitparity/bit_parity.hpp"

#include <bit>

namespace bitparity {

unsigned parity(std::uint64_t value) noexcept {
    return static_cast<unsigned>(std::popcount(value) & 1);
}

bool has_odd_parity(std::uint64_t value) noexcept {
    return parity(value) != 0U;
}

}  // namespace bitparity
