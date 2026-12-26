#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace codec {

struct ByteWindowErrorMad {
    double median{};
    double median_absolute_deviation{};
    double robust_sigma{};
    double lower_fence{};
    double upper_fence{};
    std::vector<int> residuals;
    std::vector<std::size_t> outlier_indices;

    [[nodiscard]] std::size_t outlier_count() const noexcept {
        return outlier_indices.size();
    }
};

// Residual = predicted - actual. Uses the midpoint median for even samples.
// Outliers are residuals outside median +/- (3 * 1.4826 * MAD).
[[nodiscard]] std::optional<ByteWindowErrorMad>
byte_window_error_mad(std::span<const std::uint8_t> actual,
                      std::span<const std::uint8_t> predicted);

} // namespace codec
