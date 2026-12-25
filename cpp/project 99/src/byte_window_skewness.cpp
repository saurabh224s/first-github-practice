#include "codec/byte_window_skewness.hpp"
#include "codec/byte_window_frequency.hpp"
#include <cmath>
namespace codec {
std::optional<ByteWindowSkewness> byte_skewness_in_window(
    const BytePositionIndex& index, const std::size_t begin,
    const std::size_t end) {
    if (begin >= end) return std::nullopt;
    const auto frequencies = byte_frequency_in_window(index, begin, end);
    std::size_t count = 0;
    long double weighted_sum = 0.0L;
    for (std::size_t value = 0; value < frequencies.size(); ++value) {
        count += frequencies[value];
        weighted_sum += static_cast<long double>(value) *
                        static_cast<long double>(frequencies[value]);
    }
    if (count == 0) return std::nullopt;
    const long double population = static_cast<long double>(count);
    const long double mean = weighted_sum / population;
    long double second_sum = 0.0L;
    long double third_sum = 0.0L;
    for (std::size_t value = 0; value < frequencies.size(); ++value) {
        const long double delta = static_cast<long double>(value) - mean;
        const long double frequency = static_cast<long double>(frequencies[value]);
        second_sum += delta * delta * frequency;
        third_sum += delta * delta * delta * frequency;
    }
    const long double variance = second_sum / population;
    const long double third_moment = third_sum / population;
    std::optional<double> skewness;
    if (variance > 0.0L) {
        const long double deviation = std::sqrt(variance);
        skewness = static_cast<double>(
            third_moment / (deviation * deviation * deviation));
    }
    return ByteWindowSkewness{count, static_cast<double>(mean),
        static_cast<double>(variance), static_cast<double>(third_moment), skewness};
}
}  // namespace codec
