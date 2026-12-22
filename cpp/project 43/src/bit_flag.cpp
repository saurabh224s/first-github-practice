#include "bitflagkit/bit_flag.hpp"
namespace bitflagkit {
namespace {
[[nodiscard]] bool valid(unsigned position) noexcept { return position < 64U; }
}
std::optional<std::uint64_t> set_bit(std::uint64_t value, unsigned position) noexcept {
    if (!valid(position)) return std::nullopt;
    return value | (std::uint64_t{1} << position);
}
std::optional<std::uint64_t> clear_bit(std::uint64_t value, unsigned position) noexcept {
    if (!valid(position)) return std::nullopt;
    return value & ~(std::uint64_t{1} << position);
}
std::optional<std::uint64_t> toggle_bit(std::uint64_t value, unsigned position) noexcept {
    if (!valid(position)) return std::nullopt;
    return value ^ (std::uint64_t{1} << position);
}
std::optional<bool> test_bit(std::uint64_t value, unsigned position) noexcept {
    if (!valid(position)) return std::nullopt;
    return (value & (std::uint64_t{1} << position)) != 0U;
}
}
