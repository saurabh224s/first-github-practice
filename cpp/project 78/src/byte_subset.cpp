#include "codec/byte_subset.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>

namespace byte_subset {
namespace {
void require_sorted(const std::vector<std::uint8_t>& values, const char* name) {
    if (!std::is_sorted(values.begin(), values.end())) {
        throw std::invalid_argument(std::string(name) + " must be sorted");
    }
}
} // namespace

bool is_subset_sorted(const std::vector<std::uint8_t>& candidate,
                      const std::vector<std::uint8_t>& sorted_values) {
    require_sorted(candidate, "candidate");
    require_sorted(sorted_values, "sorted_values");

    std::size_t candidate_index = 0;
    std::size_t values_index = 0;

    while (candidate_index < candidate.size() && values_index < sorted_values.size()) {
        if (candidate[candidate_index] == sorted_values[values_index]) {
            ++candidate_index;
            ++values_index;
        } else if (candidate[candidate_index] > sorted_values[values_index]) {
            ++values_index;
        } else {
            return false;
        }
    }

    return candidate_index == candidate.size();
}

} // namespace byte_subset
