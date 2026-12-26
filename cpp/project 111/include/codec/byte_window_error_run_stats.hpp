#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
namespace codec {
enum class ErrorRunSign : std::uint8_t { negative = 0, zero = 1, positive = 2 };
struct ByteWindowErrorRunStats {
    std::size_t observation_count{};
    std::size_t run_count{};
    std::array<std::size_t, 3> runs_by_sign{};
    std::size_t longest_run{};
    double mean_run_length{};
    unsigned max_absolute_residual{};
};
[[nodiscard]] std::optional<ByteWindowErrorRunStats>
byte_window_error_run_stats(std::span<const std::uint8_t> actual,
                            std::span<const std::uint8_t> predicted);
} // namespace codec
