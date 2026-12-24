#include "select/byte_kth.hpp"

#include <algorithm>
#include <functional>

namespace byte_kth {

std::optional<std::uint8_t> kth_largest(
    const std::vector<std::uint8_t>& values,
    const std::size_t k) {
    if (k == 0 || k > values.size()) {
        return std::nullopt;
    }

    // Work on a copy so selection never changes the caller's vector.
    auto selected = values;
    const auto boundary = selected.begin() + static_cast<std::ptrdiff_t>(k - 1);
    std::nth_element(selected.begin(), boundary, selected.end(),
                     std::greater<std::uint8_t>{});
    return *boundary;
}

}  // namespace byte_kth
