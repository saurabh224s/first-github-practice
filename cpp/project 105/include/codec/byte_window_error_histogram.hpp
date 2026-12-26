#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
namespace codec {
inline constexpr std::size_t byte_error_histogram_bins = 511;
struct ByteWindowErrorHistogram {
    std::size_t count{};
    std::array<std::size_t, byte_error_histogram_bins> frequencies{};
    [[nodiscard]] std::size_t frequency(int error) const noexcept {
        return error < -255 || error > 255 ? 0U : frequencies[static_cast<std::size_t>(error + 255)];
    }
};
// Error is predicted - actual, in [-255,255]. Empty or mismatched inputs
// are invalid. The returned histogram owns its fixed-size frequency table.
[[nodiscard]] std::optional<ByteWindowErrorHistogram>
byte_window_error_histogram(std::span<const std::uint8_t> actual,
                            std::span<const std::uint8_t> predicted);
} // namespace codec
