#include "codec/byte_window_error_run_distribution.hpp"

#include <algorithm>

namespace codec {
namespace {
int sign_of(int value) noexcept {
    return (value > 0) - (value < 0);
}
}  // namespace

ErrorRunDistribution analyze_error_run_distribution(
    std::span<const int> residuals) {
    ErrorRunDistribution result;
    result.observation_count = residuals.size();
    if (residuals.empty()) {
        return result;
    }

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
    const auto [minimum, maximum] =
        std::minmax_element(lengths.begin(), lengths.end());
    result.shortest_run = *minimum;
    result.longest_run = *maximum;
    result.mean_run_length = static_cast<double>(residuals.size()) /
                             static_cast<double>(result.run_count);

    std::sort(lengths.begin(), lengths.end());
    const std::size_t middle = lengths.size() / 2;
    if (lengths.size() % 2 == 1) {
        result.median_run_length = static_cast<double>(lengths[middle]);
    } else {
        result.median_run_length =
            (static_cast<double>(lengths[middle - 1]) +
             static_cast<double>(lengths[middle])) / 2.0;
    }

    result.frequency_by_length.assign(result.longest_run + 1, 0);
    for (const std::size_t length : lengths) {
        ++result.frequency_by_length[length];
    }
    return result;
}

}  // namespace codec
