#include "durationkit/duration.hpp"
#include <iostream>
#include <string>
int main() {
    int failures = 0;
    auto check = [&](bool ok, const char* name) { if (!ok) { std::cerr << "FAIL: " << name << '\n'; ++failures; } };
    std::chrono::milliseconds value{};
    std::string error;
    check(durationkit::parse_duration("1h30m15s250ms", value, error) && value.count() == 5415250, "compound duration");
    check(durationkit::parse_duration("0s", value, error) && value.count() == 0, "zero duration");
    check(durationkit::parse_duration("2d", value, error) && value.count() == 172800000, "days");
    check(durationkit::parse_duration("1500ms", value, error) && value.count() == 1500, "milliseconds suffix");
    check(durationkit::format_duration(std::chrono::milliseconds{5415250}) == "1h30m15s250ms", "canonical formatting");
    check(!durationkit::parse_duration("", value, error), "empty rejected");
    check(!durationkit::parse_duration("2x", value, error), "unknown unit rejected");
    check(!durationkit::parse_duration("1m2h", value, error), "out-of-order units rejected");
    check(!durationkit::parse_duration("1s1s", value, error), "duplicate unit rejected");
    check(!durationkit::parse_duration("-1s", value, error), "negative rejected");
    check(!durationkit::parse_duration("999999999999999999999d", value, error), "integer overflow rejected");
    if (failures) return 1;
    std::cout << "11 checks passed\n";
    return 0;
}
