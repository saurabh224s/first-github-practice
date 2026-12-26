#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>
namespace codec {
enum class ErrorSign : std::uint8_t { negative = 0, zero = 1, positive = 2 };
struct ErrorRun {
    ErrorSign sign{};
    std::size_t begin{};
    std::size_t length{};
    int first_residual{};
    int last_residual{};
};
struct ByteWindowErrorRuns {
    std::vector<int> residuals;
    std::vector<ErrorRun> runs;
    std::size_t observation_count{};
    [[nodiscard]] std::size_t run_count() const noexcept { return runs.size(); }
};
[[nodiscard]] std::optional<ByteWindowErrorRuns>
byte_window_error_runs(std::span<const std::uint8_t> actual,
                       std::span<const std::uint8_t> predicted);
} // namespace codec
