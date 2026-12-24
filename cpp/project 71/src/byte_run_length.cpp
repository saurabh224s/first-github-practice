#include "codec/byte_run_length.hpp"

#include <limits>
#include <stdexcept>

namespace byte_run_length {

std::vector<Run> encode(const std::vector<std::uint8_t>& bytes) {
    std::vector<Run> runs;
    if (bytes.empty()) {
        return runs;
    }

    runs.reserve(bytes.size());
    std::uint8_t current = bytes.front();
    std::size_t length = 1;

    for (std::size_t i = 1; i < bytes.size(); ++i) {
        if (bytes[i] == current) {
            ++length;
        } else {
            runs.push_back(Run{current, length});
            current = bytes[i];
            length = 1;
        }
    }
    runs.push_back(Run{current, length});
    return runs;
}

std::vector<std::uint8_t> decode(const std::vector<Run>& runs) {
    std::size_t total = 0;
    for (const Run& run : runs) {
        if (run.length == 0) {
            throw std::invalid_argument("run length must be positive");
        }
        if (run.length > std::numeric_limits<std::size_t>::max() - total) {
            throw std::length_error("decoded size overflows size_t");
        }
        total += run.length;
    }

    std::vector<std::uint8_t> bytes;
    if (total > bytes.max_size()) {
        throw std::length_error("decoded data exceeds vector max_size");
    }
    bytes.reserve(total);
    for (const Run& run : runs) {
        bytes.insert(bytes.end(), run.length, run.value);
    }
    return bytes;
}

} // namespace byte_run_length
