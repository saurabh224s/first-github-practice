#include "stats/byte_quartiles.hpp"

#include <algorithm>
#include <cstddef>

namespace byte_quartiles {
namespace {

[[nodiscard]] std::size_t nearest_rank_index(std::size_t size,
                                             std::size_t percentile) {
    // ceil(percentile * size / 100) - 1, using integer arithmetic.
    return (percentile * size + 99U) / 100U - 1U;
}

}  // namespace

std::optional<Quartiles> summarize(
    const std::vector<std::uint8_t>& values) {
    if (values.empty()) {
        return std::nullopt;
    }

    auto ordered = values;
    std::sort(ordered.begin(), ordered.end());

    return Quartiles{
        ordered[nearest_rank_index(ordered.size(), 25U)],
        ordered[nearest_rank_index(ordered.size(), 50U)],
        ordered[nearest_rank_index(ordered.size(), 75U)]
    };
}

}  // namespace byte_quartiles
