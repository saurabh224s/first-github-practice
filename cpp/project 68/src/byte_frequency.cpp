#include "stats/byte_frequency.hpp"
namespace byte_frequency {
Histogram count(const std::vector<std::uint8_t>& bytes) {
    Histogram result{};
    for (const auto value : bytes) {
        ++result[value];
    }
    return result;
}
}
