#include "codec/byte_window_error_run_stats.hpp"
#include <algorithm>
#include <cstdlib>
namespace codec {
namespace {
ErrorRunSign classify(int residual) noexcept {
    if (residual < 0) return ErrorRunSign::negative;
    if (residual > 0) return ErrorRunSign::positive;
    return ErrorRunSign::zero;
}
}
std::optional<ByteWindowErrorRunStats>
byte_window_error_run_stats(std::span<const std::uint8_t> actual,
                            std::span<const std::uint8_t> predicted) {
    if (actual.empty() || actual.size() != predicted.size()) return std::nullopt;
    ByteWindowErrorRunStats stats;
    stats.observation_count = actual.size();
    ErrorRunSign previous = ErrorRunSign::zero;
    std::size_t current_length = 0;
    for (std::size_t i = 0; i < actual.size(); ++i) {
        const int residual = static_cast<int>(predicted[i]) - static_cast<int>(actual[i]);
        const auto sign = classify(residual);
        stats.max_absolute_residual = std::max(stats.max_absolute_residual,
            static_cast<unsigned>(std::abs(residual)));
        if (current_length == 0 || sign != previous) {
            ++stats.run_count;
            ++stats.runs_by_sign[static_cast<std::size_t>(sign)];
            current_length = 1;
            previous = sign;
        } else {
            ++current_length;
        }
        stats.longest_run = std::max(stats.longest_run, current_length);
    }
    stats.mean_run_length = static_cast<double>(stats.observation_count) /
                            static_cast<double>(stats.run_count);
    return stats;
}
} // namespace codec
