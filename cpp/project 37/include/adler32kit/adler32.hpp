#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
namespace adler32kit {
inline constexpr std::uint32_t initial_state = 1U;
[[nodiscard]] std::uint32_t update(std::uint32_t state, std::span<const std::byte> bytes) noexcept;
[[nodiscard]] std::uint32_t checksum(std::span<const std::byte> bytes) noexcept;
}  // namespace adler32kit
