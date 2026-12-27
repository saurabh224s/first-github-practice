#include "codec/byte_window_error_run_magnitude_outliers.hpp"
#include <climits>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace {
int checks = 0;
void require(bool condition, const char* label) {
    ++checks;
    if (!condition) { std::cerr << "FAIL: " << label << '\n'; std::exit(1); }
}
bool close(long double a, long double b) { return std::fabs(a - b) < 1e-12L; }
}
int main() {
    using codec::analyze_error_run_magnitude_outliers;
    const std::vector<int> sample{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto p = analyze_error_run_magnitude_outliers(sample);
    require(p.observation_count == 9, "observation count");
    require(p.run_count == 4, "run count");
    require(p.runs.size() == 4, "run details size");
    require(p.runs[0].start_index == 0 && p.runs[0].length == 2, "first run location");
    require(close(p.runs[0].mean_absolute_magnitude, 1.5L), "first run mean");
    require(p.runs[1].start_index == 2 && p.runs[1].length == 2, "second run location");
    require(close(p.runs[1].mean_absolute_magnitude, 3.0L), "second run mean");
    require(p.runs[2].start_index == 4 && p.runs[2].length == 3, "third run location");
    require(close(p.runs[2].mean_absolute_magnitude, 6.0L), "third run mean");
    require(p.runs[3].start_index == 7 && p.runs[3].length == 2, "fourth run location");
    require(close(p.runs[3].mean_absolute_magnitude, 2.0L), "fourth run mean");
    require(close(p.first_quartile, 1.5L), "nearest-rank q1");
    require(close(p.third_quartile, 3.0L), "nearest-rank q3");
    require(close(p.interquartile_range, 1.5L), "iqr");
    require(close(p.lower_fence, -0.75L), "lower fence");
    require(close(p.upper_fence, 5.25L), "upper fence");
    require(p.outlier_run_indices.size() == 1 && p.outlier_run_indices[0] == 2, "upper outlier index");
    const std::vector<int> empty;
    const auto e = analyze_error_run_magnitude_outliers(empty);
    require(e.observation_count == 0 && e.run_count == 0, "empty counts");
    require(e.runs.empty() && e.sorted_run_mean_magnitudes.empty(), "empty vectors");
    require(e.outlier_run_indices.empty(), "empty outliers");
    const std::vector<int> zeros{0, 0, 0};
    const auto z = analyze_error_run_magnitude_outliers(zeros);
    require(z.run_count == 1 && z.outlier_run_indices.empty(), "zero-only run");
    const std::vector<int> same{2, 4, 6, 8};
    const auto s = analyze_error_run_magnitude_outliers(same);
    require(s.run_count == 1 && s.outlier_run_indices.empty(), "single same-sign run");
    const std::vector<int> equal{1, -1, 1, -1};
    const auto q = analyze_error_run_magnitude_outliers(equal);
    require(q.run_count == 4 && close(q.interquartile_range, 0), "zero iqr");
    require(q.outlier_run_indices.empty(), "zero iqr no outliers");
    const std::vector<int> extremes{INT_MIN, INT_MAX};
    const auto x = analyze_error_run_magnitude_outliers(extremes);
    require(x.run_count == 2, "extreme values split");
    require(x.runs[0].mean_absolute_magnitude > static_cast<long double>(INT_MAX), "INT_MIN magnitude safe");
    const std::vector<int> alternating{1, -2, 3, -4, 5, -100};
    const auto a = analyze_error_run_magnitude_outliers(alternating);
    require(a.run_count == 6, "alternating run count");
    require(!a.outlier_run_indices.empty(), "extreme run detected");
    std::cout << checks << " checks passed\n";
}
