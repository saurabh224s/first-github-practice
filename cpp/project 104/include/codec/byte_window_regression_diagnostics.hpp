#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
namespace codec {
struct ByteWindowRegressionDiagnostics {
    std::size_t count{};
    double mean_error{}; // prediction - actual; positive means over-prediction
    double mean_absolute_error{};
    double mean_squared_error{};
    double root_mean_squared_error{};
    std::uint8_t maximum_absolute_error{};
};
// Evaluates paired actual and predicted byte values. Returns nullopt for
// empty or unequal-length inputs. Uses O(n) time and O(1) extra space.
[[nodiscard]] std::optional<ByteWindowRegressionDiagnostics>
byte_window_regression_diagnostics(std::span<const std::uint8_t> actual,
                                   std::span<const std::uint8_t> predicted);
} // namespace codec
