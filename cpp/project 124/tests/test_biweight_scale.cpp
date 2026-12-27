#include "codec/biweight_scale.hpp"
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>
namespace {
int checks = 0;
void check(bool condition, const char* message) { ++checks; if (!condition) throw std::runtime_error(message); }
bool near(long double a, long double b, long double eps = 1e-9L) { return std::fabs(a-b) <= eps; }
}
int main() {
    using codec::estimate_run_magnitude_biweight_scale;
    try {
        const std::vector<int> sample{1,2,-2,-4,3,6,9,-1,-3};
        const auto p = estimate_run_magnitude_biweight_scale(sample);
        check(p.observation_count == 9, "observation count");
        check(p.runs.size() == 4, "run count");
        check(p.runs[0].start == 0 && p.runs[0].length == 2, "first run boundaries");
        check(near(p.runs[0].mean_absolute_magnitude, 1.5L), "first run mean");
        check(near(p.median_magnitude, 2.5L), "median");
        check(near(p.mad, 0.75L), "MAD");
        check(near(p.biweight_scale, 1.735L, 0.001L), "biweight scale");
        const auto empty = estimate_run_magnitude_biweight_scale({});
        check(empty.runs.empty() && empty.biweight_scale == 0.0L, "empty input");
        const std::vector<int> one{7,8};
        check(estimate_run_magnitude_biweight_scale(one).runs.size() == 1, "one run");
        const std::vector<int> same{1,-1,1,-1};
        const auto zero = estimate_run_magnitude_biweight_scale(same);
        check(zero.mad == 0.0L && zero.biweight_scale == 0.0L, "zero MAD");
        const std::vector<int> zeros{0,0,1,-1};
        const auto z = estimate_run_magnitude_biweight_scale(zeros);
        check(z.runs.size() == 3, "zero sign class");
        const std::vector<int> extremes{std::numeric_limits<int>::min(), 1, -std::numeric_limits<int>::max()};
        const auto e = estimate_run_magnitude_biweight_scale(extremes);
        check(e.runs.size() == 3 && std::isfinite(e.runs[0].mean_absolute_magnitude), "integer extremes");
        bool threw = false;
        try { (void)estimate_run_magnitude_biweight_scale(sample, 0.0L); } catch (const std::invalid_argument&) { threw = true; }
        check(threw, "reject zero tuning constant");
        threw = false;
        try { (void)estimate_run_magnitude_biweight_scale(sample, std::numeric_limits<long double>::infinity()); } catch (const std::invalid_argument&) { threw = true; }
        check(threw, "reject infinite tuning constant");
        std::cout << checks << " checks passed\n";
    } catch (const std::exception& ex) { std::cerr << "FAIL after " << checks << " checks: " << ex.what() << '\n'; return 1; }
}
