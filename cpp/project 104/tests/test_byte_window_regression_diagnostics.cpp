#include "codec/byte_window_regression_diagnostics.hpp"
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string_view>
namespace {
int checks=0;
void check(bool ok, std::string_view name) {
    ++checks; if (!ok) { std::cerr << "FAIL: " << name << '\n'; std::exit(1); }
}
bool near(double a,double b) { return std::abs(a-b)<1e-9; }
}
int main() {
    constexpr std::array<std::uint8_t,5> actual{10,20,30,40,50};
    constexpr std::array<std::uint8_t,5> predicted{12,18,33,39,53};
    const auto r=codec::byte_window_regression_diagnostics(actual,predicted);
    check(r.has_value(),"valid result");
    check(r->count==5,"count");
    check(near(r->mean_error,1.0),"signed mean error");
    check(near(r->mean_absolute_error,2.2),"MAE");
    check(near(r->mean_squared_error,5.4),"MSE");
    check(near(r->root_mean_squared_error,std::sqrt(5.4)),"RMSE");
    check(r->maximum_absolute_error==3,"maximum error");
    constexpr std::array<std::uint8_t,3> same{4,5,6};
    const auto exact=codec::byte_window_regression_diagnostics(same,same);
    check(exact.has_value(),"exact result");
    check(near(exact->mean_error,0),"exact bias");
    check(near(exact->mean_absolute_error,0),"exact MAE");
    check(near(exact->mean_squared_error,0),"exact MSE");
    check(near(exact->root_mean_squared_error,0),"exact RMSE");
    check(exact->maximum_absolute_error==0,"exact maximum");
    constexpr std::array<std::uint8_t,3> low{10,20,30};
    constexpr std::array<std::uint8_t,3> high{8,18,28};
    const auto under=codec::byte_window_regression_diagnostics(low,high);
    check(under.has_value(),"underprediction result");
    check(near(under->mean_error,-2),"negative signed error");
    check(near(under->mean_absolute_error,2),"underprediction MAE");
    check(near(under->mean_squared_error,4),"underprediction MSE");
    check(under->maximum_absolute_error==2,"underprediction max");
    constexpr std::array<std::uint8_t,2> extremes{0,255};
    constexpr std::array<std::uint8_t,2> opposite{255,0};
    const auto edge=codec::byte_window_regression_diagnostics(extremes,opposite);
    check(edge.has_value(),"byte extremes");
    check(near(edge->mean_error,0),"extreme signed error");
    check(near(edge->mean_absolute_error,255),"extreme MAE");
    check(near(edge->mean_squared_error,65025),"extreme MSE");
    check(edge->maximum_absolute_error==255,"extreme maximum");
    constexpr std::array<std::uint8_t,0> empty{};
    check(!codec::byte_window_regression_diagnostics(empty,empty),"empty rejected");
    constexpr std::array<std::uint8_t,2> short_input{1,2};
    constexpr std::array<std::uint8_t,3> long_input{1,2,3};
    check(!codec::byte_window_regression_diagnostics(short_input,long_input),"unequal lengths rejected");
    std::cout << checks << " checks passed\n";
}
