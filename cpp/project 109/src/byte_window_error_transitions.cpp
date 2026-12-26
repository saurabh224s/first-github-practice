#include "codec/byte_window_error_transitions.hpp"

namespace codec {
namespace {
ErrorSign classify(int residual) noexcept {
    if (residual < 0) return ErrorSign::negative;
    if (residual > 0) return ErrorSign::positive;
    return ErrorSign::zero;
}
} // namespace

std::optional<double>
ByteWindowErrorTransitions::probability(ErrorSign from, ErrorSign to) const noexcept {
    const auto row = static_cast<std::size_t>(from);
    const auto column = static_cast<std::size_t>(to);
    if (row >= counts.size() || column >= counts.size() || row_totals[row] == 0)
        return std::nullopt;
    return static_cast<double>(counts[row][column]) /
           static_cast<double>(row_totals[row]);
}

std::optional<ByteWindowErrorTransitions>
byte_window_error_transitions(std::span<const std::uint8_t> actual,
                              std::span<const std::uint8_t> predicted) {
    if (actual.empty() || actual.size() != predicted.size()) return std::nullopt;

    ByteWindowErrorTransitions result;
    result.residuals.reserve(actual.size());
    for (std::size_t i = 0; i < actual.size(); ++i) {
        const int residual = static_cast<int>(predicted[i]) -
                             static_cast<int>(actual[i]);
        result.residuals.push_back(residual);
    }

    for (std::size_t i = 1; i < result.residuals.size(); ++i) {
        const auto from = static_cast<std::size_t>(classify(result.residuals[i - 1]));
        const auto to = static_cast<std::size_t>(classify(result.residuals[i]));
        ++result.counts[from][to];
        ++result.row_totals[from];
        ++result.transition_count;
    }
    return result;
}

} // namespace codec
