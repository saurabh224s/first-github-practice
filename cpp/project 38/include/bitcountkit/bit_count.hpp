#pragma once
#include <cstdint>
namespace bitcountkit {
[[nodiscard]] unsigned count_set_bits(std::uint64_t value) noexcept;
[[nodiscard]] unsigned hamming_distance(std::uint64_t lhs, std::uint64_t rhs) noexcept;
[[nodiscard]] unsigned count_leading_zeros(std::uint64_t value) noexcept;
[[nodiscard]] unsigned count_trailing_zeros(std::uint64_t value) noexcept;
}  // namespace bitcountkit
