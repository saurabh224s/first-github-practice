#include "codec/byte_window_error_run_magnitude_trimmed_mean.hpp"
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <span>
#include <stdexcept>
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
    const auto r = codec::trimmed_mean_of_error_run_magnitudes(sample, 1);
    check(r.observation_count == 9, "observation count");
    check(r.runs.size() == 4, "four sign runs");
    check(r.runs[0].start_index == 0 && r.runs[0].length == 2, "first run boundary");
    check(near(r.runs[0].mean_absolute_magnitude, 1.5L), "first run mean");
    check(near(r.runs[1].mean_absolute_magnitude, 3.0L), "second run mean");
    check(near(r.runs[2].mean_absolute_magnitude, 6.0L), "third run mean");
    check(near(r.runs[3].mean_absolute_magnitude, 2.0L), "fourth run mean");
    check(near(r.original_mean_of_run_means, 3.125L), "original mean");
    check(near(r.trimmed_mean_of_run_means, 2.5L), "one per tail trimmed mean");
    check(r.trimmed_run_indices.size() == 2, "two trimmed runs");
    check(r.trimmed_run_indices[0] == 0 && r.trimmed_run_indices[1] == 2, "trimmed indices in input order");
    check(r.retained_run_indices.size() == 2, "two retained runs");
    check(r.retained_run_indices[0] == 1 && r.retained_run_indices[1] == 3, "retained indices in input order");
    check(r.runs[2].mean_absolute_magnitude == 6.0L, "source run data not altered");
    const auto no_trim = codec::trimmed_mean_of_error_run_magnitudes(sample);
    check(near(no_trim.original_mean_of_run_means, no_trim.trimmed_mean_of_run_means), "zero trim preserves mean");
    check(no_trim.trimmed_run_indices.empty(), "zero trim excludes nothing");
    const auto empty = codec::trimmed_mean_of_error_run_magnitudes(std::span<const int>{});
    check(empty.observation_count == 0 && empty.runs.empty(), "empty input");
    check(near(empty.trimmed_mean_of_run_means, 0.0L), "empty aggregate is zero");
    constexpr std::array zeros{0, 0, 0};
    const auto zero = codec::trimmed_mean_of_error_run_magnitudes(zeros);
    check(zero.runs.size() == 1 && near(zero.runs[0].mean_absolute_magnitude, 0.0L), "zero-only run");
    constexpr std::array one{4, 8};
    const auto single = codec::trimmed_mean_of_error_run_magnitudes(one, 0);
    check(single.runs.size() == 1 && near(single.trimmed_mean_of_run_means, 6.0L), "single run");
    constexpr std::array equal{1, -1, 1, -1};
    const auto ties = codec::trimmed_mean_of_error_run_magnitudes(equal, 1);
    check(ties.trimmed_run_indices.size() == 2, "ties trim deterministic count");
    check(ties.trimmed_run_indices[0] == 0 && ties.trimmed_run_indices[1] == 3, "ties broken by original index");
    constexpr std::array extremes{std::numeric_limits<int>::min(), 0, std::numeric_limits<int>::max()};
    const auto extreme = codec::trimmed_mean_of_error_run_magnitudes(extremes);
    check(extreme.runs.size() == 3, "extreme residuals split into runs");
    check(extreme.runs[0].mean_absolute_magnitude > 2.0e9L, "INT_MIN safely widened");
    bool rejected = false;
    try { (void)codec::trimmed_mean_of_error_run_magnitudes(sample, 2); }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected, "reject trim that removes every run");
    bool empty_rejected = false;
    try { (void)codec::trimmed_mean_of_error_run_magnitudes(std::span<const int>{}, 1); }
    catch (const std::invalid_argument&) { empty_rejected = true; }
    check(empty_rejected, "reject nonzero trim on empty input");
    std::cout << checks << " checks passed\n";
}
