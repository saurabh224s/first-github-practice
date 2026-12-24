#include "select/byte_top_k.hpp"
#include <algorithm>
#include <functional>
namespace byte_top_k {
std::vector<std::uint8_t> largest(const std::vector<std::uint8_t>& values, std::size_t count) {
    count = std::min(count, values.size());
    std::vector<std::uint8_t> result(values);
    if (count == 0) return {};
    if (count < result.size()) {
        std::nth_element(result.begin(), result.begin() + static_cast<std::ptrdiff_t>(count), result.end(), std::greater<>{});
        result.resize(count);
    }
    std::sort(result.begin(), result.end(), std::greater<>{});
    return result;
}
}
