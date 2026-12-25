#include "codec/byte_window_moments.hpp"
#include "codec/byte_window_frequency.hpp"
#include <cmath>
namespace codec {
std::optional<ByteWindowMoments> byte_moments_in_window(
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
    const long double mean = weighted_sum / static_cast<long double>(count);
    long double squared_deviation_sum = 0.0L;
    for (std::size_t value = 0; value < frequencies.size(); ++value) {
        const long double delta = static_cast<long double>(value) - mean;
        squared_deviation_sum += delta * delta *
            static_cast<long double>(frequencies[value]);
    }
    const long double variance =
        squared_deviation_sum / static_cast<long double>(count);
    return ByteWindowMoments{
        count, static_cast<double>(mean), static_cast<double>(variance),
        std::sqrt(static_cast<double>(variance))};
}
}  // namespace codec
