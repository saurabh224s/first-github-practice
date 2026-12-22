#include "alignkit/align.hpp"
#include <limits>
namespace alignkit {
namespace {
bool valid_alignment(std::uint64_t alignment) noexcept {
    return alignment != 0U && (alignment & (alignment - 1U)) == 0U;
}
}
std::optional<std::uint64_t> align_down(std::uint64_t value, std::uint64_t alignment) noexcept {
    if (!valid_alignment(alignment)) return std::nullopt;
    return value & ~(alignment - 1U);
}
std::optional<std::uint64_t> align_up(std::uint64_t value, std::uint64_t alignment) noexcept {
    if (!valid_alignment(alignment)) return std::nullopt;
    const auto remainder = value & (alignment - 1U);
    if (remainder == 0U) return value;
    const auto increment = alignment - remainder;
    if (value > std::numeric_limits<std::uint64_t>::max() - increment) return std::nullopt;
    return value + increment;
}
bool is_aligned(std::uint64_t value, std::uint64_t alignment) noexcept {
    return valid_alignment(alignment) && (value & (alignment - 1U)) == 0U;
}
}
