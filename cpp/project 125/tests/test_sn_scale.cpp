#include "codec/sn_scale.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

namespace {
int checks = 0;
void expect(bool condition, const char* message) {
    ++checks;
    if (!condition) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}
bool near(long double a, long double b) { return std::fabs(a-b) < 1e-9L; }
}
int main() {
    using codec::estimate_run_magnitude_sn;
    const std::vector<int> sample{1,2,-2,-4,3,6,9,-1,-3};
    const auto p = estimate_run_magnitude_sn(sample);
    expect(p.observation_count == 9, "observation count");
    expect(p.runs.size() == 4, "four sign runs");
    expect(p.runs[0].start == 0 && p.runs[0].length == 2, "first run bounds");
    expect(near(p.runs[0].mean_absolute_magnitude, 1.5L), "first run mean");
    expect(near(p.runs[1].mean_absolute_magnitude, 3.0L), "second run mean");
    expect(near(p.runs[2].mean_absolute_magnitude, 6.0L), "third run mean");
    expect(near(p.runs[3].mean_absolute_magnitude, 2.0L), "fourth run mean");
    expect(p.inner_medians.size() == 4, "one inner median per run");
    expect(near(p.inner_medians[0], 1.0L), "inner median zero");
    expect(near(p.inner_medians[1], 1.25L), "inner median one");
    expect(near(p.inner_medians[2], 3.5L), "inner median two");
    expect(near(p.inner_medians[3], 0.75L), "inner median three");
    expect(near(p.raw_sn, 1.125L), "raw Sn");
    expect(near(p.normal_consistent_sn, 1.341675L), "normal consistent Sn");
    const std::vector<int> empty;
    const auto e = estimate_run_magnitude_sn(empty);
    expect(e.observation_count == 0 && e.runs.empty() && near(e.raw_sn, 0), "empty input");
    const std::vector<int> one{7};
    const auto s = estimate_run_magnitude_sn(one);
    expect(s.runs.size() == 1 && near(s.raw_sn, 0), "single run");
    const std::vector<int> zeros{0,0,0};
    const auto z = estimate_run_magnitude_sn(zeros);
    expect(z.runs.size() == 1 && near(z.raw_sn, 0), "zero run");
    const std::vector<int> extremes{std::numeric_limits<int>::min(), std::numeric_limits<int>::max()};
    const auto x = estimate_run_magnitude_sn(extremes);
    expect(x.runs.size() == 2 && std::isfinite(x.runs[0].mean_absolute_magnitude), "integer extremes safe");
    const std::vector<int> equal{1,-1,1,-1};
    const auto q = estimate_run_magnitude_sn(equal);
    expect(near(q.raw_sn, 0) && near(q.normal_consistent_sn, 0), "zero spread");
    std::cout << checks << " checks passed\n";
}
