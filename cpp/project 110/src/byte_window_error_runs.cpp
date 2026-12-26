#include "codec/byte_window_error_runs.hpp"
namespace codec {
namespace {
ErrorSign classify(int value) noexcept {
    if (value < 0) return ErrorSign::negative;
    if (value > 0) return ErrorSign::positive;
    return ErrorSign::zero;
}
}
std::optional<ByteWindowErrorRuns>
byte_window_error_runs(std::span<const std::uint8_t> actual,
                       std::span<const std::uint8_t> predicted) {
    if (actual.empty() || actual.size() != predicted.size()) return std::nullopt;
    ByteWindowErrorRuns result;
    result.observation_count = actual.size();
    result.residuals.reserve(actual.size());
    result.runs.reserve(actual.size());
    for (std::size_t i = 0; i < actual.size(); ++i)
        result.residuals.push_back(static_cast<int>(predicted[i]) - static_cast<int>(actual[i]));
    for (std::size_t i = 0; i < result.residuals.size(); ++i) {
        const int residual = result.residuals[i];
        const auto sign = classify(residual);
        if (result.runs.empty() || result.runs.back().sign != sign)
            result.runs.push_back(ErrorRun{sign, i, 1, residual, residual});
        else {
            ++result.runs.back().length;
            result.runs.back().last_residual = residual;
        }
    }
    return result;
}
} // namespace codec
