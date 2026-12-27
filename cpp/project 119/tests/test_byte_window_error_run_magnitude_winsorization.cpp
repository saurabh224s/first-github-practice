#include "codec/byte_window_error_run_magnitude_winsorization.hpp"
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <span>

namespace {
int checks = 0;
void check(bool condition, const char* message) {
    ++checks;
    if (!condition) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}
bool near(long double a, long double b) { return std::fabs(a - b) < 1e-9L; }
}
int main() {
    constexpr std::array sample{1, 2, -2, -4, 3, 6, 9, -1, -3};
    const auto r = codec::winsorize_error_run_magnitudes(sample);
    check(r.observation_count == 9, "observation count");
    check(r.run_count == 4 && r.runs.size() == 4, "run count");
    check(r.runs[0].start_index == 0 && r.runs[0].length == 2, "first run boundary");
    check(near(r.runs[0].original_mean_absolute_magnitude, 1.5L), "first run mean");
    check(near(r.first_quartile, 1.5L), "Q1");
    check(near(r.third_quartile, 3.0L), "Q3");
    check(near(r.interquartile_range, 1.5L), "IQR");
    check(near(r.lower_fence, -0.75L), "lower fence");
    check(near(r.upper_fence, 5.25L), "upper fence");
    check(near(r.original_mean_of_run_means, 3.125L), "original average");
    check(near(r.winsorized_mean_of_run_means, 2.9375L), "winsorized average");
    check(r.upper_clamped_count == 1 && r.lower_clamped_count == 0, "upper clamp count");
    check(r.runs[2].was_clamped, "upper run flagged");
    check(near(r.runs[2].winsorized_mean_absolute_magnitude, 5.25L), "upper value clamped to fence");
    check(!r.runs[0].was_clamped && near(r.runs[0].winsorized_mean_absolute_magnitude, 1.5L), "inlier unchanged");
    const auto e = codec::winsorize_error_run_magnitudes(std::span<const int>{});
    check(e.observation_count == 0 && e.run_count == 0 && e.runs.empty(), "empty input");
    check(near(e.original_mean_of_run_means, 0.0L), "empty original mean");
    constexpr std::array zeros{0, 0, 0};
    const auto z = codec::winsorize_error_run_magnitudes(zeros);
    check(z.run_count == 1 && near(z.runs[0].original_mean_absolute_magnitude, 0.0L), "zero run");
    check(z.lower_clamped_count == 0 && z.upper_clamped_count == 0, "zero run unchanged");
    constexpr std::array same{2, 4, 6, 8};
    const auto s = codec::winsorize_error_run_magnitudes(same);
    check(s.run_count == 1 && near(s.winsorized_mean_of_run_means, 5.0L), "single run");
    constexpr std::array alternating{1, -2, 3, -4};
    const auto a = codec::winsorize_error_run_magnitudes(alternating);
    check(a.run_count == 4 && a.lower_clamped_count == 0 && a.upper_clamped_count == 0, "alternating runs");
    constexpr std::array extremes{std::numeric_limits<int>::min(), 0, std::numeric_limits<int>::max()};
    const auto x = codec::winsorize_error_run_magnitudes(extremes);
    check(x.run_count == 3, "extreme values split into runs");
    check(x.runs[0].original_mean_absolute_magnitude > 2.0e9L, "INT_MIN magnitude safe");
    check(x.runs[2].original_mean_absolute_magnitude == static_cast<long double>(std::numeric_limits<int>::max()), "INT_MAX magnitude");
    std::cout << checks << " checks passed\n";
}
