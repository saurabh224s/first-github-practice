#include "stats/byte_percentile.hpp"
#include <algorithm>
#include <stdexcept>

namespace bytepercentile {
std::optional<std::uint8_t> percentile(const std::vector<std::uint8_t>& values,
                                      unsigned p) {
    if (p == 0 || p > 100) throw std::invalid_argument("percentile must be in [1, 100]");
    if (values.empty()) return std::nullopt;
    const std::size_t n = values.size();
    const std::size_t rank = (static_cast<std::size_t>(p) * n + 99U) / 100U;
    const std::size_t index = rank - 1U;
    std::vector<std::uint8_t> copy(values);
    std::nth_element(copy.begin(), copy.begin() + static_cast<std::ptrdiff_t>(index), copy.end());
    return copy[index];
}
}
