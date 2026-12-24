#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace byte_runs {

struct Summary {
    std::size_t run_count{};
    std::size_t longest_run{};
};

[[nodiscard]] Summary analyze(const std::vector<std::uint8_t>& bytes) noexcept;

} // namespace byte_runs
