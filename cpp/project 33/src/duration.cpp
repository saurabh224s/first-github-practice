#include "durationkit/duration.hpp"
#include <charconv>
#include <cstdint>
#include <limits>
namespace durationkit {
namespace {
struct Unit { std::string_view suffix; std::int64_t multiplier; int rank; };
constexpr Unit units[] = {{"ms", 1, 1}, {"s", 1000, 2}, {"m", 60000, 3}, {"h", 3600000, 4}, {"d", 86400000, 5}};
}
bool parse_duration(std::string_view text, std::chrono::milliseconds& result, std::string& error) {
    if (text.empty()) { error = "duration is empty"; return false; }
    std::int64_t total = 0;
    int previous_rank = 6;
    std::size_t pos = 0;
    while (pos < text.size()) {
        const std::size_t number_start = pos;
        while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') ++pos;
        if (pos == number_start) { error = "expected an unsigned integer at byte " + std::to_string(pos); return false; }
        std::int64_t amount = 0;
        const auto parsed = std::from_chars(text.data() + number_start, text.data() + pos, amount);
        if (parsed.ec != std::errc{}) { error = "duration component overflows"; return false; }
        const Unit* selected = nullptr;
        for (const auto& unit : units) {
            if (text.substr(pos).starts_with(unit.suffix) && (!selected || unit.suffix.size() > selected->suffix.size())) selected = &unit;
        }
        if (!selected) { error = "expected unit (d, h, m, s, or ms) at byte " + std::to_string(pos); return false; }
        if (selected->rank >= previous_rank) { error = "units must appear once in descending order"; return false; }
        if (amount > (std::numeric_limits<std::int64_t>::max() - total) / selected->multiplier) {
            error = "duration exceeds the supported millisecond range"; return false;
        }
        total += amount * selected->multiplier;
        previous_rank = selected->rank;
        pos += selected->suffix.size();
    }
    result = std::chrono::milliseconds{total};
    error.clear();
    return true;
}
std::string format_duration(std::chrono::milliseconds value) {
    auto remaining = value.count();
    if (remaining <= 0) return "0ms";
    std::string out;
    for (int i = 4; i >= 0; --i) {
        const auto& unit = units[i];
        const auto amount = remaining / unit.multiplier;
        if (amount > 0) {
            out += std::to_string(amount);
            out += unit.suffix;
            remaining %= unit.multiplier;
        }
    }
    return out;
}
}
