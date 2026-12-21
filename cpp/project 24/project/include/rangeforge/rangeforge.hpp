#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>
namespace rangeforge {
struct Range { std::uint64_t first; std::uint64_t last; };
std::vector<Range> parse(std::string_view input);
std::vector<Range> normalize(std::vector<Range> ranges);
std::string format(const std::vector<Range>& ranges);
}
