#include "codec/byte_position_select.hpp"
#include "codec/byte_window_moments.hpp"
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string_view>
namespace {
int checks = 0;
void check(bool condition, std::string_view name) {
    ++checks;
    if (!condition) { std::cerr << "FAIL: " << name << '\n'; std::exit(1); }
}
bool near(double a, double b) { return std::abs(a - b) < 1e-9; }
}
int main() {
    constexpr std::array<std::uint8_t, 8> sample{10,20,10,20,30,30,30,10};
    const auto index = codec::build_position_index(sample);
    const auto all = codec::byte_moments_in_window(index,0,8);
    check(all.has_value(),"full window exists");
    check(all->count==8,"full count");
    check(near(all->mean,20.0),"full mean");
    check(near(all->population_variance,75.0),"full population variance");
    check(near(all->population_standard_deviation,std::sqrt(75.0)),"full standard deviation");
    const auto pair = codec::byte_moments_in_window(index,0,2);
    check(pair && pair->count==2,"pair count");
    check(near(pair->mean,15.0),"pair mean");
    check(near(pair->population_variance,25.0),"pair variance");
    const auto constant = codec::byte_moments_in_window(index,2,3);
    check(constant && near(constant->mean,10.0),"singleton mean");
    check(near(constant->population_variance,0.0),"singleton variance");
    check(near(constant->population_standard_deviation,0.0),"singleton deviation");
    const auto suffix = codec::byte_moments_in_window(index,4,100);
    check(suffix && suffix->count==4,"end clamps to input");
    check(near(suffix->mean,25.0),"suffix mean");
    check(!codec::byte_moments_in_window(index,3,3),"empty window");
    check(!codec::byte_moments_in_window(index,7,2),"reversed window");
    check(!codec::byte_moments_in_window(index,100,200),"outside window");
    constexpr std::array<std::uint8_t,4> extremes{0,255,0,255};
    const auto extreme_index = codec::build_position_index(extremes);
    const auto extremes_result = codec::byte_moments_in_window(extreme_index,0,4);
    check(extremes_result && near(extremes_result->mean,127.5),"unsigned extremes mean");
    check(near(extremes_result->population_variance,16256.25),"unsigned extremes variance");
    constexpr std::array<std::uint8_t,0> empty{};
    const auto empty_index = codec::build_position_index(empty);
    check(!codec::byte_moments_in_window(empty_index,0,0),"empty input");
    const auto middle = codec::byte_moments_in_window(index,1,4);
    check(middle && middle->count==3,"middle count");
    check(near(middle->mean,16.6666666666667),"middle mean");
    check(near(middle->population_variance,22.2222222222222),"middle variance");
    check(near(middle->population_standard_deviation,std::sqrt(22.2222222222222)),"middle deviation");
    std::cout << checks << " checks passed\n";
}
