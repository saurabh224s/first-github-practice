#include "diffcraft.hpp"
#include <stdexcept>

namespace diffcraft {
std::vector<std::string> compare(const std::vector<std::string>& before,
                                 const std::vector<std::string>& after,
                                 std::size_t max_cells) {
    const std::size_t rows = before.size() + 1;
    const std::size_t cols = after.size() + 1;
    if (cols != 0 && rows > max_cells / cols)
        throw std::length_error("diff is too large for the configured LCS cell limit");
    std::vector<std::size_t> lcs(rows * cols, 0);
    const auto at = [&](std::size_t i, std::size_t j) -> std::size_t& {
        return lcs[i * cols + j];
    };
    for (std::size_t i = before.size(); i-- > 0;)
        for (std::size_t j = after.size(); j-- > 0;)
            at(i, j) = before[i] == after[j] ? 1 + at(i + 1, j + 1)
                : (at(i + 1, j) >= at(i, j + 1) ? at(i + 1, j) : at(i, j + 1));
    std::vector<std::string> output;
    std::size_t i = 0, j = 0;
    while (i < before.size() && j < after.size()) {
        if (before[i] == after[j]) { output.push_back(" " + before[i]); ++i; ++j; }
        else if (at(i + 1, j) >= at(i, j + 1)) output.push_back("-" + before[i++]);
        else output.push_back("+" + after[j++]);
    }
    while (i < before.size()) output.push_back("-" + before[i++]);
    while (j < after.size()) output.push_back("+" + after[j++]);
    return output;
}
}
