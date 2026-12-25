#include "codec/byte_membership.hpp"
#include <array>
#include <cstdint>
#include <iostream>
#include <stdexcept>
namespace {
int checks = 0;
void expect(bool condition, const char* message) {
    ++checks;
    if (!condition) throw std::runtime_error(message);
}
template<class F> void expect_invalid(F&& f, const char* message) {
    bool thrown = false;
    try { f(); } catch (const std::invalid_argument&) { thrown = true; }
    expect(thrown, message);
}
}
int main() {
    try {
        const std::array<std::uint8_t, 0> empty{};
        const std::array<std::uint8_t, 1> one{42};
        const std::array<std::uint8_t, 7> data{0, 2, 2, 5, 8, 13, 255};
        expect(!byte_membership::contains_sorted(empty, 0), "empty sequence");
        expect(byte_membership::contains_sorted(one, 42), "single hit");
        expect(!byte_membership::contains_sorted(one, 41), "single miss below");
        expect(!byte_membership::contains_sorted(one, 43), "single miss above");
        expect(byte_membership::contains_sorted(data, 0), "minimum byte");
        expect(byte_membership::contains_sorted(data, 255), "maximum byte");
        expect(byte_membership::contains_sorted(data, 2), "duplicate value");
        expect(byte_membership::contains_sorted(data, 5), "interior hit");
        expect(!byte_membership::contains_sorted(data, 1), "gap before");
        expect(!byte_membership::contains_sorted(data, 7), "interior gap");
        expect(!byte_membership::contains_sorted(data, 254), "gap at end");
        const std::array<std::uint8_t, 4> unsorted{1, 9, 3, 7};
        expect_invalid([&]{ (void)byte_membership::contains_sorted(unsorted, 3); }, "unsorted rejected");
        const std::array<std::uint8_t, 5> sorted{1, 3, 3, 9, 255};
        expect(byte_membership::contains_sorted(sorted, 3), "first duplicate hit");
        expect(byte_membership::contains_sorted(sorted, 9), "last interior hit");
        expect(!byte_membership::contains_sorted(sorted, 0), "below range");
        expect(!byte_membership::contains_sorted(sorted, 254), "above range gap");
        std::cout << checks << " checks passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
