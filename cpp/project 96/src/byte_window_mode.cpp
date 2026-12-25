#include "codec/byte_window_mode.hpp"

#include "codec/byte_window_frequency.hpp"

#include <cstddef>
#include <cstdint>

namespace codec {

ByteWindowMode byte_mode_in_window(
    const BytePositionIndex& index,
    const std::size_t begin,
    const std::size_t end) {
    ByteWindowMode result;
    if (begin >= end) {
        return result;
    }

    const auto frequencies = byte_frequency_in_window(index, begin, end);
    for (std::size_t value = 0; value < frequencies.size(); ++value) {
        const std::size_t count = frequencies[value];
        if (count > result.frequency) {
            result.frequency = count;
            result.values.clear();
            result.values.push_back(static_cast<std::uint8_t>(value));
        } else if (count != 0 && count == result.frequency) {
            result.values.push_back(static_cast<std::uint8_t>(value));
        }
    }
    return result;
}

}  // namespace codec
