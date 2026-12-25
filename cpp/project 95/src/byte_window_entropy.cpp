#include "codec/byte_window_entropy.hpp"

#include "codec/byte_window_frequency.hpp"

#include <cmath>
#include <cstddef>

namespace codec {

double byte_entropy_in_window(
    const BytePositionIndex& index,
    const std::size_t begin,
    const std::size_t end) {
    if (begin >= end) {
        return 0.0;
    }

    const auto frequencies = byte_frequency_in_window(index, begin, end);
    std::size_t total = 0;
    for (const auto count : frequencies) {
        total += count;
    }
    if (total == 0) {
        return 0.0;
    }

    double entropy = 0.0;
    const double sample_count = static_cast<double>(total);
    for (const auto count : frequencies) {
        if (count == 0) {
            continue;
        }
        const double probability = static_cast<double>(count) / sample_count;
        entropy -= probability * std::log2(probability);
    }
    return entropy;
}

}  // namespace codec
