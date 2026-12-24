#include "stats/byte_runs.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> sample{1, 1, 1, 2, 2, 3, 3, 3, 3, 1};
    const auto summary = byte_runs::analyze(sample);
    std::cout << "runs=" << summary.run_count
              << " longest_run=" << summary.longest_run << '\n';
}
