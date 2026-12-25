#include "codec/byte_window_kurtosis.hpp"

#include "codec/byte_window_frequency.hpp"

#include <cmath>

namespace codec {

std::optional<ByteWindowKurtosis> byte_kurtosis_in_window(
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

    // A second pass over the bounded 256-value domain avoids the
    // cancellation risk of computing central moments from raw powers.
    long double second_sum = 0.0L;
    long double fourth_sum = 0.0L;
    for (std::size_t value = 0; value < frequencies.size(); ++value) {
        const long double delta = static_cast<long double>(value) - mean;
        const long double squared = delta * delta;
        const long double frequency =
            static_cast<long double>(frequencies[value]);
        second_sum += squared * frequency;
        fourth_sum += squared * squared * frequency;
    }

    const long double variance = second_sum / population;
    const long double fourth_moment = fourth_sum / population;
    std::optional<double> excess_kurtosis;
    if (variance > 0.0L) {
        const long double standardized_fourth =
            fourth_moment / (variance * variance);
        excess_kurtosis =
            static_cast<double>(standardized_fourth - 3.0L);
    }

    return ByteWindowKurtosis{
        count,
        static_cast<double>(mean),
        static_cast<double>(variance),
        static_cast<double>(fourth_moment),
        excess_kurtosis};
}

}  // namespace codec
