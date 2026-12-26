#include "codec/byte_window_error_run_magnitude_correlation.hpp"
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
void near(double actual, double expected, const char* message) {
    expect(std::abs(actual - expected) < 1e-10, message);
}
}
int main() {
    { const auto r = codec::analyze_error_run_magnitude_correlation({}); expect(r.observation_count == 0, "empty observations"); expect(r.run_count == 0, "empty runs"); expect(!r.defined, "empty undefined"); }
    { const std::vector<int> v{0, 0, 0}; const auto r = codec::analyze_error_run_magnitude_correlation(v); expect(r.run_count == 1, "one zero run"); expect(!r.defined, "one run undefined"); }
    { const std::vector<int> v{1, -2}; const auto r = codec::analyze_error_run_magnitude_correlation(v); expect(r.run_count == 2, "two runs"); expect(!r.defined, "two runs with constant length undefined"); }
    { const std::vector<int> v{1, 2, -2, -4, 3, 6, 9, -1, -3}; const auto r = codec::analyze_error_run_magnitude_correlation(v); expect(r.run_count == 4, "four runs"); expect(r.defined, "sample correlation defined"); near(r.coefficient, 0.9509329651839314, "sample correlation"); }
    { const std::vector<int> v{1, -1, 1, -1}; const auto r = codec::analyze_error_run_magnitude_correlation(v); expect(r.run_count == 4, "alternating signs"); expect(!r.defined, "constant lengths undefined"); }
    { const std::vector<int> v{1, 1, 0, 0, -1, -1}; const auto r = codec::analyze_error_run_magnitude_correlation(v); expect(r.run_count == 3, "zero separate run"); expect(!r.defined, "equal run lengths undefined"); }
    { const std::vector<int> v{1, -2, -2, 3, 3, 3}; const auto r = codec::analyze_error_run_magnitude_correlation(v); expect(r.defined, "varying lengths and magnitudes defined"); near(r.coefficient, 1.0, "perfect positive relationship"); }
    { const std::vector<int> v{std::numeric_limits<int>::min(), -1, 2, 3, 4, -4, -5}; const auto r = codec::analyze_error_run_magnitude_correlation(v); expect(r.run_count == 3, "minimum integer handled"); expect(r.defined, "minimum integer magnitude remains finite"); }
    std::cout << checks << " checks passed\n";
}
