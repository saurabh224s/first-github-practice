#include "codec/byte_position_select.hpp"
#include "codec/byte_window_skewness.hpp"
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string_view>
namespace {
int checks = 0;
void check(bool ok, std::string_view name) {
    ++checks; if (!ok) { std::cerr << "FAIL: " << name << '\n'; std::exit(1); }
}
bool near(double a, double b) { return std::abs(a-b) < 1e-9; }
}
int main() {
    constexpr std::array<std::uint8_t,4> symmetric{1,2,3,4};
    const auto si=codec::build_position_index(symmetric);
    const auto s=codec::byte_skewness_in_window(si,0,4);
    check(s.has_value(),"symmetric result"); check(s->count==4,"symmetric count");
    check(near(s->mean,2.5),"symmetric mean");
    check(near(s->population_variance,1.25),"symmetric variance");
    check(near(s->population_third_central_moment,0.0),"symmetric third moment");
    check(s->standardized_skewness.has_value(),"symmetric coefficient exists");
    check(near(*s->standardized_skewness,0.0),"symmetric skewness zero");

    constexpr std::array<std::uint8_t,4> right{0,0,0,1};
    const auto ri=codec::build_position_index(right);
    const auto r=codec::byte_skewness_in_window(ri,0,4);
    check(r && r->count==4,"right count"); check(near(r->mean,0.25),"right mean");
    check(near(r->population_variance,0.1875),"right variance");
    check(near(r->population_third_central_moment,0.09375),"right third moment");
    check(r->standardized_skewness.has_value(),"right coefficient exists");
    check(near(*r->standardized_skewness,1.1547005383792515),"right skewness");

    constexpr std::array<std::uint8_t,4> left{0,1,1,1};
    const auto li=codec::build_position_index(left);
    const auto l=codec::byte_skewness_in_window(li,0,4);
    check(l && l->standardized_skewness,"left coefficient exists");
    check(*l->standardized_skewness<0.0,"left skewness negative");

    constexpr std::array<std::uint8_t,3> flat{42,42,42};
    const auto fi=codec::build_position_index(flat);
    const auto f=codec::byte_skewness_in_window(fi,0,3);
    check(f && near(f->population_variance,0.0),"constant variance zero");
    check(f && !f->standardized_skewness,"constant skewness undefined");

    const auto part=codec::byte_skewness_in_window(si,1,4);
    check(part && part->count==3,"partial count");
    check(near(part->mean,3.0),"partial mean");
    check(near(*part->standardized_skewness,0.0),"partial symmetry");
    const auto clamp=codec::byte_skewness_in_window(si,2,100);
    check(clamp && clamp->count==2,"end clamps to input");
    check(!codec::byte_skewness_in_window(si,2,2),"empty window");
    check(!codec::byte_skewness_in_window(si,3,1),"reversed window");
    check(!codec::byte_skewness_in_window(si,100,200),"out-of-range window");

    constexpr std::array<std::uint8_t,4> extremes{0,0,255,255};
    const auto ei=codec::build_position_index(extremes);
    const auto e=codec::byte_skewness_in_window(ei,0,4);
    check(e && near(e->mean,127.5),"unsigned extremes mean");
    check(e && near(*e->standardized_skewness,0.0),"extreme symmetry");
    constexpr std::array<std::uint8_t,0> empty{};
    const auto empty_index=codec::build_position_index(empty);
    check(!codec::byte_skewness_in_window(empty_index,0,0),"empty input");
    std::cout << checks << " checks passed\n";
}
