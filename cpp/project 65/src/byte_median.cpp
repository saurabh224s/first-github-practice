#include "stat/byte_median.hpp"
#include <algorithm>
namespace byte_median {
std::optional<double> median(const std::vector<std::uint8_t>& values) {
    if (values.empty()) return std::nullopt;
    auto ordered = values;
    const auto middle = ordered.begin() + static_cast<std::ptrdiff_t>(ordered.size() / 2);
    std::nth_element(ordered.begin(), middle, ordered.end());
    const double upper = static_cast<double>(*middle);
    if (ordered.size() % 2 != 0) return upper;
    const auto lower_it = std::max_element(ordered.begin(), middle);
    return (static_cast<double>(*lower_it) + upper) / 2.0;
}
}
