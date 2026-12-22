#pragma once
#include <cstdint>
#include <optional>
namespace bitflagkit {
// Bit positions are zero-based: position 0 is the least-significant bit.
// Invalid positions (64 or greater) return std::nullopt.
[[nodiscard]] std::optional<std::uint64_t> set_bit(std::uint64_t value, unsigned position) noexcept;
[[nodiscard]] std::optional<std::uint64_t> clear_bit(std::uint64_t value, unsigned position) noexcept;
[[nodiscard]] std::optional<std::uint64_t> toggle_bit(std::uint64_t value, unsigned position) noexcept;
[[nodiscard]] std::optional<bool> test_bit(std::uint64_t value, unsigned position) noexcept;
}
