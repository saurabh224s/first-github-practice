#include "codec/byte_window_error_run_entropy.hpp"

#include <algorithm>
#include <cmath>

namespace codec {
namespace {
int sign_of(int value) noexcept { return (value > 0) - (value < 0); }
}  // namespace

ErrorRunEntropy analyze_error_run_entropy(std::span<const int> residuals) {
    ErrorRunEntropy result;
    result.observation_count = residuals.size();
    if (residuals.empty()) return result;

    std::vector<std::size_t> lengths;
    lengths.reserve(residuals.size());
    std::size_t current_length = 1;
    int current_sign = sign_of(residuals.front());
    for (std::size_t i = 1; i < residuals.size(); ++i) {
        const int next_sign = sign_of(residuals[i]);
        if (next_sign == current_sign) {
            ++current_length;
        } else {
            lengths.push_back(current_length);
            current_length = 1;
            current_sign = next_sign;
        }
    }
    lengths.push_back(current_length);
    result.run_count = lengths.size();
    const auto max_length = *std::max_element(lengths.begin(), lengths.end());
    result.frequency_by_length.assign(max_length + 1, 0);
    for (const auto length : lengths) ++result.frequency_by_length[length];

    std::size_t occupied_bins = 0;
    for (std::size_t length = 1; length < result.frequency_by_length.size(); ++length) {
        const auto frequency = result.frequency_by_length[length];
        if (frequency == 0) continue;
        ++occupied_bins;
        const double probability = static_cast<double>(frequency) /
                                   static_cast<double>(result.run_count);
        result.shannon_entropy_bits -= probability * std::log2(probability);
    }
    if (occupied_bins > 1) {
        result.normalized_entropy = result.shannon_entropy_bits /
                                    std::log2(static_cast<double>(occupied_bins));
    }
    return result;
}

}  // namespace codec
