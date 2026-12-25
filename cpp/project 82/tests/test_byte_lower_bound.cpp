#include "codec/byte_lower_bound.hpp"

#include <array>
#include <cstdint>
#include <exception>
#include <iostream>
#include <stdexcept>

namespace {
int checks = 0;
void expect(bool condition, const char* label) {
    ++checks;
    if (!condition) throw std::runtime_error(label);
}
template <typename F> void expect_invalid(F&& action, const char* label) {
    ++checks;
    try { action(); } catch (const std::invalid_argument&) { return; }
    throw std::runtime_error(label);
}
}
int main() {
    try {
        using byte_lower_bound::find;
        const std::array<std::uint8_t, 0> empty{};
        const std::array<std::uint8_t, 1> one{7};
        const std::array<std::uint8_t, 7> values{1, 2, 2, 5, 8, 13, 21};
        const std::array<std::uint8_t, 4> zeros{0, 0, 0, 0};
        const std::array<std::uint8_t, 3> maxes{255, 255, 255};
        expect(find(empty, 0) == 0, "empty input");
        expect(find(one, 0) == 0, "singleton below");
        expect(find(one, 7) == 0, "singleton equal");
        expect(find(one, 8) == 1, "singleton above");
        expect(find(values, 1) == 0, "first element");
        expect(find(values, 2) == 1, "first duplicate");
        expect(find(values, 3) == 3, "interior gap");
        expect(find(values, 5) == 3, "present interior");
        expect(find(values, 21) == 6, "last element");
        expect(find(values, 22) == 7, "above maximum");
        expect(find(values, 0) == 0, "below minimum");
        expect(find(zeros, 0) == 0, "all zero values");
        expect(find(zeros, 1) == 4, "after zero run");
        expect(find(maxes, 255) == 0, "all maximum values");
        expect(find(maxes, 254) == 0, "before maximum run");
        const std::array<std::uint8_t, 3> unsorted{1, 9, 4};
        expect_invalid([&] { (void)find(unsorted, 4); }, "unsorted input rejected");
        const std::array<std::uint8_t, 3> descending{3, 2, 1};
        expect_invalid([&] { (void)find(descending, 2); }, "descending input rejected");
        std::cout << checks << " checks passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
