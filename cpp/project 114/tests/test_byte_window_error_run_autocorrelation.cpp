#include "codec/byte_window_error_run_autocorrelation.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>
namespace {
int checks = 0;
void expect(bool condition, const char* message) {
    ++checks; if (!condition) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}
void near(double actual, double expected, const char* message) {
    expect(std::abs(actual - expected) < 1e-10, message);
}
}
int main() {
    {
        const auto r = codec::analyze_error_run_autocorrelation({}, 0);
        expect(r.observation_count == 0, "empty observation count");
        expect(r.run_count == 0, "empty run count");
        expect(!r.defined, "empty sequence undefined");
    }
    {
        const std::vector<int> v{0, 0, 0};
        const auto r = codec::analyze_error_run_autocorrelation(v, 0);
        expect(r.run_count == 1, "single run");
        expect(r.defined, "lag zero defined");
        near(r.coefficient, 1.0, "lag zero identity");
    }
    {
        const std::vector<int> v{1, -1, 1, -1};
        const auto r = codec::analyze_error_run_autocorrelation(v, 1);
        expect(r.run_count == 4, "alternating signs form four runs");
        expect(!r.defined, "constant unit runs have undefined lag-one correlation");
    }
    {
        const std::vector<int> v{1, 1, -1, 1, 1, -1, -1, 1, -1, -1, -1};
        const auto r = codec::analyze_error_run_autocorrelation(v, 1);
        expect(r.run_count == 6, "six extracted runs");
        expect(r.defined, "varying lag-one series defined");
        near(r.coefficient, -0.7637626158259733, "lag-one correlation for sample run lengths");
    }
    {
        const std::vector<int> v{1, 1, -1, -1, 1, 1, -1, -1};
        const auto r = codec::analyze_error_run_autocorrelation(v, 1);
        expect(r.run_count == 4, "four equal runs");
        expect(!r.defined, "constant run lengths have undefined correlation");
    }
    {
        const std::vector<int> v{1, -1};
        const auto r = codec::analyze_error_run_autocorrelation(v, 1);
        expect(r.run_count == 2, "two runs");
        expect(!r.defined, "one aligned pair insufficient");
    }
    {
        const std::vector<int> v{1, 1, -1, -1, 1, 1};
        const auto r = codec::analyze_error_run_autocorrelation(v, 3);
        expect(!r.defined, "lag equal to run count undefined");
    }
    {
        const std::vector<int> v{1, 1, -1, -1, 1, 1, -1, -1};
        const auto r = codec::analyze_error_run_autocorrelation(v, 99);
        expect(r.lag == 99, "requested lag retained");
        expect(!r.defined, "lag beyond run count undefined");
    }
    {
        const std::vector<int> v{1, 1, 0, 0, -1, -1};
        const auto r = codec::analyze_error_run_autocorrelation(v, 1);
        expect(r.run_count == 3, "zero is distinct sign category");
        expect(!r.defined, "equal two-length runs undefined");
    }
    std::cout << checks << " checks passed\n";
}
