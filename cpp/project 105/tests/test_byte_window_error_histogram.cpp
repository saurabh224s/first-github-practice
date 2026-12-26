#include "codec/byte_window_error_histogram.hpp"
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <span>
#include <string>
namespace {
int checks = 0;
void expect(bool condition, const char* name) {
    ++checks;
    if (!condition) { std::cerr << "FAIL: " << name << '\n'; std::exit(1); }
}
}
int main() {
    using codec::byte_window_error_histogram;
    constexpr std::array<std::uint8_t, 5> a{10,20,30,40,50};
    constexpr std::array<std::uint8_t, 5> p{12,18,33,39,53};
    const auto h = byte_window_error_histogram(a,p);
    expect(h.has_value(), "valid input");
    expect(h->count == 5, "observation count");
    expect(h->frequency(2) == 1, "positive error +2");
    expect(h->frequency(-2) == 1, "negative error -2");
    expect(h->frequency(3) == 2, "repeated positive error +3");
    expect(h->frequency(-1) == 1, "negative error -1");
    expect(h->frequency(0) == 0, "absent zero error");
    expect(h->frequency(-255) == 0, "minimum error boundary");
    expect(h->frequency(255) == 0, "maximum error boundary");
    expect(h->frequency(-256) == 0, "below range query");
    expect(h->frequency(256) == 0, "above range query");
    constexpr std::array<std::uint8_t, 3> same{7,7,7};
    const auto exact = byte_window_error_histogram(same,same);
    expect(exact.has_value(), "exact predictions");
    expect(exact->frequency(0) == 3, "zero-error multiplicity");
    expect(exact->count == 3, "exact count");
    constexpr std::array<std::uint8_t, 2> lo{0,255};
    constexpr std::array<std::uint8_t, 2> hi{255,0};
    const auto extremes = byte_window_error_histogram(lo,hi);
    expect(extremes.has_value(), "extreme byte values");
    expect(extremes->frequency(255) == 1, "maximum positive residual");
    expect(extremes->frequency(-255) == 1, "maximum negative residual");
    expect(!byte_window_error_histogram(std::span<const std::uint8_t>{}, std::span<const std::uint8_t>{}), "empty input rejected");
    constexpr std::array<std::uint8_t, 1> one{1};
    expect(!byte_window_error_histogram(one, same), "unequal lengths rejected");
    expect(!byte_window_error_histogram(same, one), "unequal lengths reverse rejected");
    const auto repeated = byte_window_error_histogram(a,p);
    std::size_t total = 0;
    for (const auto n : repeated->frequencies) total += n;
    expect(total == repeated->count, "all bins sum to count");
    expect(repeated->frequency(300) == 0, "invalid lookup safe");
    std::cout << checks << " checks passed\n";
    return 0;
}
