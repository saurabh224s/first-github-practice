#include "bitbounds/bit_bounds.hpp"
#include <bit>
#include <limits>
namespace bitbounds {
bool is_power_of_two(std::uint64_t value) noexcept {
    return value != 0 && (value & (value - 1)) == 0;
}
std::optional<std::uint64_t> floor_power_of_two(std::uint64_t value) noexcept {
    if (value == 0) return std::nullopt;
    return std::uint64_t{1} << (63U - static_cast<unsigned>(std::countl_zero(value)));
}
std::optional<std::uint64_t> ceil_power_of_two(std::uint64_t value) noexcept {
    if (value == 0) return std::nullopt;
    if (is_power_of_two(value)) return value;
    const unsigned width = 64U - static_cast<unsigned>(std::countl_zero(value));
    if (width >= 64U) return std::nullopt;
    return std::uint64_t{1} << width;
}
}
