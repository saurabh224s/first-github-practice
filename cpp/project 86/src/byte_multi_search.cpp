#include "codec/byte_multi_search.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>

namespace byte_multi_search {

std::vector<std::optional<std::size_t>> search_many(
    std::span<const std::uint8_t> values,
    std::span<const std::uint8_t> queries) {
    if (!std::is_sorted(values.begin(), values.end())) {
        throw std::invalid_argument("values must be sorted");
    }

    std::vector<std::size_t> order(queries.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&queries](std::size_t left, std::size_t right) {
        if (queries[left] != queries[right]) {
            return queries[left] < queries[right];
        }
        return left < right;
    });

    std::vector<std::optional<std::size_t>> results(queries.size());
    std::size_t value_index = 0;
    for (const std::size_t query_index : order) {
        const std::uint8_t target = queries[query_index];
        while (value_index < values.size() && values[value_index] < target) {
            ++value_index;
        }
        if (value_index < values.size() && values[value_index] == target) {
            results[query_index] = value_index;
        }
    }
    return results;
}

} // namespace byte_multi_search
