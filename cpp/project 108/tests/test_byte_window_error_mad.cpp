#include "codec/byte_window_error_mad.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <span>
#include <vector>

namespace {
int checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { std::cerr << "FAIL line " << __LINE__ << ": " #expr "\n"; return 1; } } while (false)
bool near(double a, double b) { return std::abs(a-b) < 1e-6; }
}
int main() {
    using codec::byte_window_error_mad;
    constexpr std::array<std::uint8_t,8> a{20,20,20,20,20,20,20,20};
    constexpr std::array<std::uint8_t,8> p{20,21,19,20,22,20,20,50};
    const auto r=byte_window_error_mad(a,p);
    CHECK(r.has_value());
    CHECK(r->residuals.size()==8);
    CHECK(r->median==0.0);
    CHECK(r->median_absolute_deviation==0.5);
    CHECK(near(r->robust_sigma,0.7413));
    CHECK(near(r->lower_fence,-2.2239));
    CHECK(near(r->upper_fence,2.2239));
    CHECK(r->outlier_count()==1);
    CHECK(r->outlier_indices[0]==7);
    CHECK(r->residuals[7]==30);

    constexpr std::array<std::uint8_t,4> actual2{10,10,10,10};
    constexpr std::array<std::uint8_t,4> pred2{12,12,12,12};
    const auto constant=byte_window_error_mad(actual2,pred2);
    CHECK(constant.has_value());
    CHECK(constant->median==2.0);
    CHECK(constant->median_absolute_deviation==0.0);
    CHECK(constant->outlier_count()==0);

    constexpr std::array<std::uint8_t,4> neg{10,10,10,10};
    constexpr std::array<std::uint8_t,4> negp{8,8,8,8};
    const auto negative=byte_window_error_mad(neg,negp);
    CHECK(negative && negative->median==-2.0);
    CHECK(negative->outlier_count()==0);

    constexpr std::array<std::uint8_t,2> lo{0,255}, hi{255,0};
    const auto extremes=byte_window_error_mad(lo,hi);
    CHECK(extremes && extremes->residuals[0]==255 && extremes->residuals[1]==-255);
    CHECK(!byte_window_error_mad(std::span<const std::uint8_t>{},std::span<const std::uint8_t>{}));
    CHECK(!byte_window_error_mad(std::span<const std::uint8_t>{a.data(),1},std::span<const std::uint8_t>{p.data(),2}));
    std::cout << checks << " checks passed\n";
}
