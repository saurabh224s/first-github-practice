#pragma once
#include <cstdint>
#include <optional>
#include <vector>
namespace bitscankit {
// Return the least-significant set/clear bit index, or nullopt when none exists.
[[nodiscard]] std::optional<unsigned> first_set_bit(std::uint64_t value) noexcept;
[[nodiscard]] std::optional<unsigned> first_clear_bit(std::uint64_t value) noexcept;
// Return set-bit positions in ascending order (least-significant first).
[[nodiscard]] std::vector<unsigned> set_bit_positions(std::uint64_t value);
}
