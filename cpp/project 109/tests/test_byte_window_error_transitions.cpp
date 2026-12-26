#include "codec/byte_window_error_transitions.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <span>

namespace {
int checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { std::cerr << "FAIL line " << __LINE__ << ": " #expr "\\n"; return 1; } } while (false)
bool near(double a, double b) { return (a - b < 1e-9) && (b - a < 1e-9); }
}

int main() {
    using codec::ErrorSign;
    using codec::byte_window_error_transitions;
    constexpr std::array<std::uint8_t, 6> actual{10,20,30,40,50,60};
    constexpr std::array<std::uint8_t, 6> predicted{8,20,33,39,55,65};
    const auto r = byte_window_error_transitions(actual, predicted);
    CHECK(r.has_value());
    CHECK(r->residuals.size() == 6);
    CHECK(r->residuals[0] == -2 && r->residuals[1] == 0 && r->residuals[2] == 3);
    CHECK(r->transition_count == 5);
    CHECK(r->counts[0][1] == 1);
    CHECK(r->counts[1][2] == 1);
    CHECK(r->counts[2][0] == 1);
    CHECK(r->counts[0][2] == 1);
    CHECK(r->counts[2][2] == 1);
    CHECK(r->row_totals[0] == 2);
    CHECK(r->row_totals[1] == 1);
    CHECK(r->row_totals[2] == 2);
    CHECK(near(*r->probability(ErrorSign::negative, ErrorSign::zero), 0.5));
    CHECK(near(*r->probability(ErrorSign::negative, ErrorSign::positive), 0.5));
    CHECK(near(*r->probability(ErrorSign::positive, ErrorSign::positive), 0.5));
    CHECK(near(*r->probability(ErrorSign::zero, ErrorSign::negative), 0.0));

    constexpr std::array<std::uint8_t, 1> one_a{4}, one_p{4};
    const auto single = byte_window_error_transitions(one_a, one_p);
    CHECK(single && single->transition_count == 0);
    CHECK(!single->probability(ErrorSign::zero, ErrorSign::zero));

    constexpr std::array<std::uint8_t, 3> same_a{10,10,10};
    constexpr std::array<std::uint8_t, 3> same_p{12,12,12};
    const auto same = byte_window_error_transitions(same_a, same_p);
    CHECK(same && same->counts[2][2] == 2);
    CHECK(near(*same->probability(ErrorSign::positive, ErrorSign::positive), 1.0));

    constexpr std::array<std::uint8_t, 2> extremes_a{0,255};
    constexpr std::array<std::uint8_t, 2> extremes_p{255,0};
    const auto extremes = byte_window_error_transitions(extremes_a, extremes_p);
    CHECK(extremes && extremes->residuals[0] == 255 && extremes->residuals[1] == -255);
    CHECK(extremes->counts[2][0] == 1);
    CHECK(!byte_window_error_transitions(std::span<const std::uint8_t>{},
                                         std::span<const std::uint8_t>{}));
    CHECK(!byte_window_error_transitions(std::span<const std::uint8_t>{actual.data(), 1},
                                         std::span<const std::uint8_t>{predicted.data(), 2}));
    std::cout << checks << " checks passed\\n";
}
