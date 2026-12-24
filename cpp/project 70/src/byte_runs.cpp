#include "stats/byte_runs.hpp"

namespace byte_runs {

Summary analyze(const std::vector<std::uint8_t>& bytes) noexcept {
    Summary result{};
    if (bytes.empty()) {
        return result;
    }

    result.run_count = 1;
    std::size_t current_run = 1;
    result.longest_run = 1;

    for (std::size_t i = 1; i < bytes.size(); ++i) {
        if (bytes[i] == bytes[i - 1]) {
            ++current_run;
        } else {
            ++result.run_count;
            current_run = 1;
        }

        if (current_run > result.longest_run) {
            result.longest_run = current_run;
        }
    }
    return result;
}

} // namespace byte_runs
