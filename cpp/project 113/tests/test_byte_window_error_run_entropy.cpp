#include "codec/byte_window_error_run_entropy.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace {
int checks = 0;
void expect(bool condition, const char* message) {
    ++checks;
    if (!condition) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}
void near(double actual, double expected, const char* message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}
}
int main() {
    {
        const auto r = codec::analyze_error_run_entropy({});
        expect(r.observation_count == 0, "empty observations");
        expect(r.run_count == 0, "empty runs");
        expect(r.frequency_by_length.empty(), "empty histogram");
        near(r.shannon_entropy_bits, 0.0, "empty entropy");
        near(r.normalized_entropy, 0.0, "empty normalized entropy");
    }
    {
        const std::vector<int> v{0, 0, 0};
        const auto r = codec::analyze_error_run_entropy(v);
        expect(r.run_count == 1, "one run");
        expect(r.frequency_by_length[3] == 1, "one length-three run");
        near(r.shannon_entropy_bits, 0.0, "one category entropy");
        near(r.normalized_entropy, 0.0, "one category normalized");
    }
    {
        const std::vector<int> v{-1, 1, -1, 1};
        const auto r = codec::analyze_error_run_entropy(v);
        expect(r.run_count == 4, "alternating creates four runs");
        expect(r.frequency_by_length[1] == 4, "four unit runs");
        near(r.shannon_entropy_bits, 0.0, "identical run lengths entropy");
        near(r.normalized_entropy, 0.0, "identical run lengths normalized");
    }
    {
        const std::vector<int> v{-2, -1, 3, -5, 5, 5, 5, 0, 0};
        const auto r = codec::analyze_error_run_entropy(v);
        expect(r.observation_count == 9, "sample observations");
        expect(r.run_count == 5, "sample run count");
        expect(r.frequency_by_length[1] == 2, "sample length one");
        expect(r.frequency_by_length[2] == 2, "sample length two");
        expect(r.frequency_by_length[3] == 1, "sample length three");
        near(r.shannon_entropy_bits, 1.5219280948873621, "sample entropy");
        near(r.normalized_entropy, 0.9602297178607613, "sample normalized entropy");
    }
    {
        const std::vector<int> v{1, -1, 1, -1, 1, -1};
        const auto r = codec::analyze_error_run_entropy(v);
        near(r.shannon_entropy_bits, 0.0, "six equal unit runs");
        expect(r.frequency_by_length[1] == 6, "six unit run histogram");
    }
    {
        const std::vector<int> v{1, 1, -1, -1, 1, 1, -1, -1};
        const auto r = codec::analyze_error_run_entropy(v);
        expect(r.run_count == 4, "four equal length runs");
        expect(r.frequency_by_length[2] == 4, "four length-two runs");
        near(r.shannon_entropy_bits, 0.0, "equal length-two entropy");
    }
    {
        const std::vector<int> v{1, -1, -1, 1, 1, 1};
        const auto r = codec::analyze_error_run_entropy(v);
        expect(r.run_count == 3, "three distinct length runs");
        expect(r.frequency_by_length[1] == 1, "one length one");
        expect(r.frequency_by_length[2] == 1, "one length two");
        expect(r.frequency_by_length[3] == 1, "one length three");
        near(r.shannon_entropy_bits, std::log2(3.0), "uniform three-bin entropy");
        near(r.normalized_entropy, 1.0, "uniform entropy normalized to one");
    }
    {
        const std::vector<int> v{1, 1, 0, 0, -1, -1};
        const auto r = codec::analyze_error_run_entropy(v);
        expect(r.run_count == 3, "zero is separate sign class");
        expect(r.frequency_by_length[2] == 3, "three length-two runs");
        near(r.shannon_entropy_bits, 0.0, "zero-separated equal lengths");
    }
    std::cout << checks << " checks passed\n";
}
