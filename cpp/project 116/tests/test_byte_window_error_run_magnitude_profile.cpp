#include "codec/byte_window_error_run_magnitude_profile.hpp"

#include <climits>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <span>
#include <vector>

namespace {
int checks = 0;
void require(bool condition, const char* message) {
    ++checks;
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}
bool close(long double a, long double b) {
    return std::fabs(a - b) < 1e-12L;
}
}

int main() {
    using codec::analyze_error_run_magnitude_profile;
    const std::vector<int> sample{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto p = analyze_error_run_magnitude_profile(sample);
    require(p.observation_count == 9, "observation count");
    require(p.run_count == 4, "run count");
    require(p.runs.size() == 4, "run records");
    require(p.runs[0].start_index == 0 && p.runs[0].length == 2, "first run bounds");
    require(p.runs[0].sign == 1 && close(p.runs[0].total_absolute_magnitude, 3), "first run magnitude");
    require(close(p.runs[0].mean_absolute_magnitude, 1.5L), "first run mean");
    require(p.runs[0].peak_absolute_residual == 2, "first run peak");
    require(p.runs[1].start_index == 2 && p.runs[1].length == 2 && p.runs[1].sign == -1, "second run");
    require(close(p.runs[1].mean_absolute_magnitude, 3), "second run mean");
    require(p.runs[2].start_index == 4 && p.runs[2].length == 3, "third run bounds");
    require(close(p.runs[2].mean_absolute_magnitude, 6), "third run mean");
    require(p.runs[2].peak_absolute_residual == 9, "third run peak");
    require(p.runs[3].start_index == 7 && p.runs[3].length == 2 && p.runs[3].sign == -1, "fourth run");
    require(close(p.total_absolute_magnitude, 31), "total magnitude");
    require(close(p.mean_run_magnitude, 31.0L / 4.0L), "overall mean run magnitude");
    require(close(p.minimum_run_mean_magnitude, 1.5L), "minimum run mean");
    require(close(p.maximum_run_mean_magnitude, 6), "maximum run mean");

    const std::vector<int> empty;
    const auto e = analyze_error_run_magnitude_profile(empty);
    require(e.observation_count == 0 && e.run_count == 0 && e.runs.empty(), "empty input");

    const std::vector<int> zeros{0, 0, 0};
    const auto z = analyze_error_run_magnitude_profile(zeros);
    require(z.run_count == 1 && z.runs[0].sign == 0, "zero is a run category");
    require(close(z.runs[0].mean_absolute_magnitude, 0), "zero magnitude");

    const std::vector<int> alternating{1, -1, 1, -1};
    const auto a = analyze_error_run_magnitude_profile(alternating);
    require(a.run_count == 4 && a.runs[3].start_index == 3, "alternating signs");

    const std::vector<int> extremes{INT_MIN, INT_MAX};
    const auto x = analyze_error_run_magnitude_profile(extremes);
    require(x.run_count == 2, "extreme signed values");
    require(x.runs[0].peak_absolute_residual == INT_MAX, "INT_MIN peak safely bounded");
    require(x.total_absolute_magnitude > static_cast<long double>(INT_MAX), "wide magnitude sum");

    std::cout << checks << " checks passed\n";
}
