#include "codec/byte_window_error_run_stats.hpp"
#include <array>
#include <iostream>
#include <span>
namespace { int checks = 0; }
#define CHECK(x) do { ++checks; if (!(x)) { std::cerr << "FAIL line " << __LINE__ << ": " #x "\n"; return 1; } } while (false)
int main() {
    using namespace codec;
    constexpr std::array<std::uint8_t, 8> a{20,20,20,20,20,20,20,20};
    constexpr std::array<std::uint8_t, 8> p{18,19,23,15,25,25,25,50};
    const auto s = byte_window_error_run_stats(a,p);
    CHECK(s.has_value());
    CHECK(s->observation_count == 8);
    CHECK(s->run_count == 4);
    CHECK(s->runs_by_sign[0] == 2);
    CHECK(s->runs_by_sign[1] == 0);
    CHECK(s->runs_by_sign[2] == 2);
    CHECK(s->longest_run == 4);
    CHECK(s->mean_run_length == 2.0);
    CHECK(s->max_absolute_residual == 30);
    constexpr std::array<std::uint8_t, 4> za{7,7,7,7};
    const auto zero = byte_window_error_run_stats(za,za);
    CHECK(zero && zero->run_count == 1);
    CHECK(zero->runs_by_sign[1] == 1);
    CHECK(zero->longest_run == 4);
    CHECK(zero->mean_run_length == 4.0);
    constexpr std::array<std::uint8_t, 3> na{10,10,10}, np{9,8,7};
    const auto neg = byte_window_error_run_stats(na,np);
    CHECK(neg && neg->runs_by_sign[0] == 1);
    CHECK(neg->longest_run == 3 && neg->max_absolute_residual == 3);
    constexpr std::array<std::uint8_t, 3> pa{10,10,10}, pp{11,12,13};
    const auto pos = byte_window_error_run_stats(pa,pp);
    CHECK(pos && pos->runs_by_sign[2] == 1);
    CHECK(pos->longest_run == 3);
    constexpr std::array<std::uint8_t, 2> ea{0,255}, ep{255,0};
    const auto extremes = byte_window_error_run_stats(ea,ep);
    CHECK(extremes && extremes->max_absolute_residual == 255);
    CHECK(extremes->run_count == 2 && extremes->longest_run == 1);
    constexpr std::array<std::uint8_t, 1> one{3};
    const auto single = byte_window_error_run_stats(one,one);
    CHECK(single && single->run_count == 1 && single->mean_run_length == 1.0);
    CHECK(!byte_window_error_run_stats(std::span<const std::uint8_t>{}, std::span<const std::uint8_t>{}));
    CHECK(!byte_window_error_run_stats(std::span<const std::uint8_t>{a.data(), 2}, std::span<const std::uint8_t>{p.data(), 3}));
    std::cout << checks << " checks passed\n";
}
