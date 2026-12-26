#pragma once

#include <cstddef>
#include <span>
#include <vector>

namespace codec {

struct ErrorRunEntropy {
    std::size_t observation_count{};
    std::size_t run_count{};
    std::vector<std::size_t> frequency_by_length;
    double shannon_entropy_bits{};
    double normalized_entropy{};
};

// Measures uncertainty in the empirical distribution of consecutive
// negative/zero/positive residual-sign run lengths. Empty and single-run
// inputs have zero entropy. Normalized entropy is zero when fewer than two
// distinct run lengths occur; otherwise it is H/log2(number of bins used).
[[nodiscard]] ErrorRunEntropy analyze_error_run_entropy(
    std::span<const int> residuals);

}  // namespace codec
