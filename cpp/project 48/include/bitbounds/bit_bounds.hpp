#pragma once
#include <cstdint>
#include <optional>
namespace bitbounds {
[[nodiscard]] bool is_power_of_two(std::uint64_t value) noexcept;
[[nodiscard]] std::optional<std::uint64_t> floor_power_of_two(std::uint64_t value) noexcept;
[[nodiscard]] std::optional<std::uint64_t> ceil_power_of_two(std::uint64_t value) noexcept;
}
