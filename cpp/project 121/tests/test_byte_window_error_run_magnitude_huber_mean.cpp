#include "codec/byte_window_error_run_magnitude_huber_mean.hpp"
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <span>
#include <stdexcept>
namespace {
int checks = 0;
void check(bool ok, const char* message) { ++checks; if (!ok) { std::cerr << "FAIL: " << message << '\\n'; std::exit(1); } }
bool near(long double a, long double b, long double eps=1e-8L) { return std::fabs(a-b) < eps; }
}
int main() {
    constexpr std::array sample{1,2,-2,-4,3,6,9,-1,-3};
    const auto r = codec::huber_mean_of_error_run_magnitudes(sample, 1.5L);
    check(r.observation_count==9, "observation count");
    check(r.runs.size()==4, "four sign runs");
    check(r.runs[0].start_index==0 && r.runs[0].length==2, "first run boundary");
    check(near(r.runs[0].mean_absolute_magnitude,1.5L), "first run magnitude");
    check(near(r.runs[1].mean_absolute_magnitude,3.0L), "second run magnitude");
    check(near(r.runs[2].mean_absolute_magnitude,6.0L), "third run magnitude");
    check(near(r.runs[3].mean_absolute_magnitude,2.0L), "fourth run magnitude");
    check(near(r.arithmetic_mean_of_run_means,3.125L), "arithmetic mean");
    check(r.huber_mean_of_run_means>=1.5L && r.huber_mean_of_run_means<=6.0L, "estimate within range");
    check(r.huber_mean_of_run_means<r.arithmetic_mean_of_run_means, "large value influence reduced");
    check(r.iterations>0 && r.iterations<=128, "bounded bisection iterations");
    check(near(r.delta,1.5L), "delta retained");
    constexpr std::array constant{5,-5,5,-5};
    const auto c=codec::huber_mean_of_error_run_magnitudes(constant);
    check(c.runs.size()==4, "alternating signs form four runs");
    check(near(c.huber_mean_of_run_means,5.0L), "constant magnitudes remain constant");
    constexpr std::array zero{0,0,0};
    const auto z=codec::huber_mean_of_error_run_magnitudes(zero);
    check(z.runs.size()==1 && near(z.huber_mean_of_run_means,0.0L), "zero-only input");
    constexpr std::array one{7,8};
    const auto single=codec::huber_mean_of_error_run_magnitudes(one);
    check(single.runs.size()==1 && near(single.huber_mean_of_run_means,7.5L), "single run");
    constexpr std::array extreme{std::numeric_limits<int>::min(),std::numeric_limits<int>::min()};
    const auto e=codec::huber_mean_of_error_run_magnitudes(extreme);
    check(e.runs.size()==1, "INT_MIN run accepted");
    check(near(e.huber_mean_of_run_means,2147483648.0L), "INT_MIN magnitude safe");
    const auto empty=codec::huber_mean_of_error_run_magnitudes(std::span<const int>{});
    check(empty.runs.empty() && empty.observation_count==0, "empty input");
    check(near(empty.huber_mean_of_run_means,0.0L), "empty result is zero");
    bool zero_delta=false; try { (void)codec::huber_mean_of_error_run_magnitudes(sample,0.0L); } catch(const std::invalid_argument&) { zero_delta=true; }
    check(zero_delta, "zero delta rejected");
    bool negative_delta=false; try { (void)codec::huber_mean_of_error_run_magnitudes(sample,-1.0L); } catch(const std::invalid_argument&) { negative_delta=true; }
    check(negative_delta, "negative delta rejected");
    bool nan_delta=false; try { (void)codec::huber_mean_of_error_run_magnitudes(sample,std::numeric_limits<long double>::quiet_NaN()); } catch(const std::invalid_argument&) { nan_delta=true; }
    check(nan_delta, "NaN delta rejected");
    const auto broad=codec::huber_mean_of_error_run_magnitudes(sample,1000.0L);
    check(near(broad.huber_mean_of_run_means,broad.arithmetic_mean_of_run_means), "large delta approaches arithmetic mean");
    std::cout << checks << " checks passed\\n";
}
