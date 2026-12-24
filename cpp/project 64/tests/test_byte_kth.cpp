#include "select/byte_kth.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

namespace {
int checks = 0;
int failures = 0;

void check(bool condition, const char* label) {
    ++checks;
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << label << '\n';
    }
}
}  // namespace

int main() {
    const std::vector<std::uint8_t> values{12, 4, 9, 9, 1, 255, 33};
    const auto original = values;

    check(byte_kth::kth_largest(values, 1) == 255, "largest is rank one");
    check(byte_kth::kth_largest(values, 2) == 33, "second largest");
    check(byte_kth::kth_largest(values, 4) == 9, "duplicates retain rank");
    check(byte_kth::kth_largest(values, values.size()) == 1, "last valid rank");
    check(!byte_kth::kth_largest(values, 0), "zero rank is invalid");
    check(!byte_kth::kth_largest(values, values.size() + 1), "rank past end is invalid");
    check(!byte_kth::kth_largest({}, 1), "empty input is invalid");
    check(byte_kth::kth_largest({0, 128, 255}, 2) == 128, "byte boundaries");
    check(byte_kth::kth_largest({7}, 1) == 7, "single element");
    check(values == original, "input remains unchanged");

    if (failures != 0) {
        std::cerr << failures << " of " << checks << " checks failed\n";
        return 1;
    }
    std::cout << checks << " checks passed\n";
    return 0;
}
