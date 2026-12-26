#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
namespace codec {
inline constexpr std::size_t byte_error_quantile_bins = 511;
struct ByteWindowErrorQuantiles {
    std::size_t count{};
    std::array<std::size_t, byte_error_quantile_bins> frequencies{};
    [[nodiscard]] std::optional<int> quantile(double probability) const noexcept;
    [[nodiscard]] std::optional<int> median() const noexcept { return quantile(0.5); }
};
// Nearest-rank quantile over residuals predicted-actual in [-255,255].
// Empty/mismatched spans are invalid; probability must be in (0,1].
[[nodiscard]] std::optional<ByteWindowErrorQuantiles>
byte_window_error_quantiles(std::span<const std::uint8_t> actual,
                            std::span<const std::uint8_t> predicted);
} // namespace codec
