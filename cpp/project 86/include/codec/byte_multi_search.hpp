#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace byte_multi_search {

// Finds the first index of each query in sorted values. Missing values map to nullopt.
// Query order is preserved. Throws invalid_argument if values are not sorted.
[[nodiscard]] std::vector<std::optional<std::size_t>> search_many(
    std::span<const std::uint8_t> values,
    std::span<const std::uint8_t> queries);

} // namespace byte_multi_search
