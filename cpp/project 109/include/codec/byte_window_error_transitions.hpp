#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace codec {

enum class ErrorSign : std::size_t { negative = 0, zero = 1, positive = 2 };

struct ByteWindowErrorTransitions {
    std::vector<int> residuals;
    std::array<std::array<std::size_t, 3>, 3> counts{};
    std::array<std::size_t, 3> row_totals{};
    std::size_t transition_count{};

    [[nodiscard]] std::optional<double> probability(ErrorSign from,
                                                    ErrorSign to) const noexcept;
};

// Residual = predicted - actual. Counts adjacent transitions between the
// negative, zero, and positive residual-sign classes. Empty/mismatched inputs
// return nullopt; a single observation is valid and has zero transitions.
[[nodiscard]] std::optional<ByteWindowErrorTransitions>
byte_window_error_transitions(std::span<const std::uint8_t> actual,
                              std::span<const std::uint8_t> predicted);

} // namespace codec
