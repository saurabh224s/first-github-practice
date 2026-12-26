#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>
namespace codec {
struct ByteWindowErrorOutliers {
    std::size_t count{};
    int q1{};
    int q3{};
    int interquartile_range{};
    double lower_fence{};
    double upper_fence{};
    std::vector<int> residuals;
    std::vector<std::size_t> outlier_indices;
    [[nodiscard]] std::size_t outlier_count() const noexcept { return outlier_indices.size(); }
};
// Uses Tukey's 1.5*IQR fences over residuals (predicted - actual).
// Empty or unequal input spans are rejected.
[[nodiscard]] std::optional<ByteWindowErrorOutliers>
byte_window_error_outliers(std::span<const std::uint8_t> actual,
                           std::span<const std::uint8_t> predicted);
} // namespace codec
