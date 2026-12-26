#include "codec/byte_window_error_runs.hpp"
#include <array>
#include <iostream>
int main() {
    constexpr std::array<std::uint8_t, 6> actual{10, 20, 30, 40, 50, 60};
    constexpr std::array<std::uint8_t, 6> predicted{8, 19, 33, 35, 55, 65};
    const auto result = codec::byte_window_error_runs(actual, predicted);
    if (!result) return 1;
    std::cout << "observations=" << result->observation_count << "\n"
              << "runs=" << result->run_count() << "\n";
    for (const auto& run : result->runs) {
        const char* label = run.sign == codec::ErrorSign::negative ? "negative" :
                            run.sign == codec::ErrorSign::positive ? "positive" : "zero";
        std::cout << label << " begin=" << run.begin << " length=" << run.length
                  << " first=" << run.first_residual << " last=" << run.last_residual << "\n";
    }
}
