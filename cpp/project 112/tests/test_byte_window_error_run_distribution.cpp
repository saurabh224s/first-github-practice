#include "codec/byte_window_error_run_distribution.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace {
int checks = 0;
void expect(bool condition, const char* message) {
    ++checks;
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}
void near(double actual, double expected, const char* message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}
}  // namespace

int main() {
    {
        const auto r = codec::analyze_error_run_distribution({});
        expect(r.observation_count == 0, "empty observation count");
        expect(r.run_count == 0, "empty run count");
        expect(r.frequency_by_length.empty(), "empty histogram");
    }
    {
        const std::vector<int> values{0};
        const auto r = codec::analyze_error_run_distribution(values);
        expect(r.run_count == 1, "single run count");
        expect(r.shortest_run == 1 && r.longest_run == 1, "single run bounds");
        near(r.mean_run_length, 1.0, "single mean");
        near(r.median_run_length, 1.0, "single median");
        expect(r.frequency_by_length[1] == 1, "single frequency");
    }
    {
        const std::vector<int> values{-2, -1, 3, -5, 5, 5, 5, 0, 0};
        const auto r = codec::analyze_error_run_distribution(values);
        expect(r.observation_count == 9, "observation count");
        expect(r.run_count == 5, "run count");
        expect(r.shortest_run == 1, "shortest run");
        expect(r.longest_run == 3, "longest run");
        near(r.mean_run_length, 1.8, "mean run length");
        near(r.median_run_length, 2.0, "median run length");
        expect(r.frequency_by_length[1] == 2, "length-one frequency");
        expect(r.frequency_by_length[2] == 2, "length-two frequency");
        expect(r.frequency_by_length[3] == 1, "length-three frequency");
    }
    {
        const std::vector<int> values{-1, 1, -1, 1};
        const auto r = codec::analyze_error_run_distribution(values);
        expect(r.run_count == 4, "alternating signs split every observation");
        near(r.mean_run_length, 1.0, "alternating mean");
        near(r.median_run_length, 1.0, "alternating median");
    }
    {
        const std::vector<int> values{4, 2, 0, 0, -3, -8};
        const auto r = codec::analyze_error_run_distribution(values);
        expect(r.run_count == 3, "sign transitions include zero category");
        expect(r.frequency_by_length[2] == 3, "three runs of length two");
        near(r.median_run_length, 2.0, "even-count median");
    }
    std::cout << checks << " checks passed\n";
}
