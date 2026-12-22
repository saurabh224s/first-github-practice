#pragma once
#include <cstdint>
#include <optional>
namespace alignkit {
// Alignment must be a nonzero power of two. nullopt indicates invalid input/overflow.
[[nodiscard]] std::optional<std::uint64_t> align_down(std::uint64_t value, std::uint64_t alignment) noexcept;
[[nodiscard]] std::optional<std::uint64_t> align_up(std::uint64_t value, std::uint64_t alignment) noexcept;
[[nodiscard]] bool is_aligned(std::uint64_t value, std::uint64_t alignment) noexcept;
}
