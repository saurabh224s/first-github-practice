#include "rangeforge/rangeforge.hpp"
#include <algorithm>
#include <charconv>
#include <cctype>
#include <stdexcept>
namespace rangeforge {
namespace {
std::string_view trim(std::string_view s) {
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front()))) s.remove_prefix(1);
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) s.remove_suffix(1);
    return s;
}
std::uint64_t number(std::string_view s) {
    s = trim(s);
    if (s.empty()) throw std::invalid_argument("missing range endpoint");
    std::uint64_t value{};
    const auto result = std::from_chars(s.data(), s.data() + s.size(), value);
    if (result.ec != std::errc{} || result.ptr != s.data() + s.size())
        throw std::invalid_argument("invalid or out-of-range integer");
    return value;
}
}
std::vector<Range> parse(std::string_view input) {
    std::vector<Range> ranges;
    while (true) {
        const auto comma = input.find(',');
        const auto item = trim(input.substr(0, comma));
        if (item.empty()) throw std::invalid_argument("empty range item");
        const auto dash = item.find('-');
        if (dash == std::string_view::npos) {
            const auto value = number(item);
            ranges.push_back({value, value});
        } else {
            if (item.find('-', dash + 1) != std::string_view::npos)
                throw std::invalid_argument("too many range separators");
            const auto first = number(item.substr(0, dash));
            const auto last = number(item.substr(dash + 1));
            if (first > last) throw std::invalid_argument("range start exceeds range end");
            ranges.push_back({first, last});
        }
        if (comma == std::string_view::npos) break;
        input.remove_prefix(comma + 1);
    }
    return ranges;
}
std::vector<Range> normalize(std::vector<Range> ranges) {
    for (const auto& r : ranges)
        if (r.first > r.last) throw std::invalid_argument("range start exceeds range end");
    std::sort(ranges.begin(), ranges.end(), [](const Range& a, const Range& b) {
        return a.first < b.first || (a.first == b.first && a.last < b.last);
    });
    std::vector<Range> merged;
    for (const auto& current : ranges) {
        if (merged.empty()) { merged.push_back(current); continue; }
        auto& previous = merged.back();
        const bool adjacent = previous.last != UINT64_MAX && current.first == previous.last + 1;
        if (current.first <= previous.last || adjacent) previous.last = std::max(previous.last, current.last);
        else merged.push_back(current);
    }
    return merged;
}
std::string format(const std::vector<Range>& ranges) {
    std::string out;
    for (const auto& r : ranges) {
        if (!out.empty()) out += ", ";
        out += std::to_string(r.first);
        if (r.first != r.last) out += "-" + std::to_string(r.last);
    }
    return out;
}
}
