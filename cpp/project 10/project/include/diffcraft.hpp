#pragma once
#include <cstddef>
#include <string>
#include <vector>

namespace diffcraft {
std::vector<std::string> compare(const std::vector<std::string>& before,
                                 const std::vector<std::string>& after,
                                 std::size_t max_cells = 4'000'000);
}
