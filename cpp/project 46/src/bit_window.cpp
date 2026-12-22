#include "bitwindow/bit_window.hpp"

#include <limits>

namespace bitwindow {

std::optional<std::uint64_t> low_mask(unsigned width) noexcept {
    if (width == 0 || width > 64) {
        return std::nullopt;
    }
    if (width == 64) {
        return std::numeric_limits<std::uint64_t>::max();
    }
    return (std::uint64_t{1} << width) - 1;
}

std::optional<std::uint64_t> range_mask(unsigned first, unsigned width) noexcept {
    if (first >= 64 || width == 0 || width > 64 - first) {
        return std::nullopt;
    }
    const auto mask = low_mask(width);
    if (!mask) {
        return std::nullopt;
    }
    return *mask << first;
}

}  // namespace bitwindow
