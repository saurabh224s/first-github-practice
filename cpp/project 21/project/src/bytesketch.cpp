#include "bytesketch/bytesketch.hpp"
#include <cmath>
#include <istream>
namespace bytesketch {
Statistics analyze(std::istream& input) {
    Statistics result;
    char character{};
    while (input.get(character)) {
        const auto byte = static_cast<unsigned char>(character);
        ++result.total_bytes;
        ++result.frequencies[byte];
        if (byte >= 32U && byte <= 126U) ++result.printable_ascii;
        if (byte == 9U || byte == 10U || byte == 11U || byte == 12U ||
            byte == 13U || byte == 32U) ++result.whitespace_ascii;
        if (byte == 0U) ++result.zero_bytes;
    }
    if (result.total_bytes != 0U) {
        for (const auto count : result.frequencies) {
            if (count == 0U) continue;
            const double p = static_cast<double>(count) /
                             static_cast<double>(result.total_bytes);
            result.entropy_bits_per_byte -= p * std::log2(p);
        }
    }
    return result;
}
}  // namespace bytesketch
