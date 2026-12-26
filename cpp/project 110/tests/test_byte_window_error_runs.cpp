#include "codec/byte_window_error_runs.hpp"
#include <array>
#include <iostream>
#include <span>
namespace { int checks = 0; }
#define CHECK(x) do { ++checks; if (!(x)) { std::cerr << "FAIL line " << __LINE__ << ": " #x "\n"; return 1; } } while (false)
int main() {
    using namespace codec;
    constexpr std::array<std::uint8_t, 6> a{10,20,30,40,50,60};
    constexpr std::array<std::uint8_t, 6> p{8,19,33,35,55,65};
    const auto r = byte_window_error_runs(a,p);
    CHECK(r); CHECK(r->observation_count == 6); CHECK(r->residuals.size() == 6);
    CHECK(r->residuals[0] == -2 && r->residuals[5] == 5); CHECK(r->run_count() == 4);
    CHECK(r->runs[0].sign == ErrorSign::negative && r->runs[0].begin == 0 && r->runs[0].length == 2);
    CHECK(r->runs[0].first_residual == -2 && r->runs[0].last_residual == -1);
    CHECK(r->runs[1].sign == ErrorSign::positive && r->runs[1].begin == 2 && r->runs[1].length == 1);
    CHECK(r->runs[2].sign == ErrorSign::negative && r->runs[2].begin == 3 && r->runs[2].length == 1);
    CHECK(r->runs[3].sign == ErrorSign::positive && r->runs[3].begin == 4 && r->runs[3].length == 2);
    CHECK(r->runs[3].last_residual == 5);
    constexpr std::array<std::uint8_t,3> z{4,4,4};
    const auto zero = byte_window_error_runs(z,z);
    CHECK(zero && zero->run_count() == 1 && zero->runs[0].sign == ErrorSign::zero);
    CHECK(zero->runs[0].length == 3 && zero->runs[0].begin == 0);
    constexpr std::array<std::uint8_t,2> ea{0,255}, ep{255,0};
    const auto extremes = byte_window_error_runs(ea,ep);
    CHECK(extremes && extremes->residuals[0] == 255 && extremes->residuals[1] == -255);
    CHECK(extremes->run_count() == 2);
    constexpr std::array<std::uint8_t,1> one{7};
    const auto single = byte_window_error_runs(one,one);
    CHECK(single && single->run_count() == 1 && single->runs[0].length == 1);
    CHECK(!byte_window_error_runs(std::span<const std::uint8_t>{},std::span<const std::uint8_t>{}));
    CHECK(!byte_window_error_runs(std::span<const std::uint8_t>{a.data(),1},std::span<const std::uint8_t>{p.data(),2}));
    std::cout << checks << " checks passed\n";
}
