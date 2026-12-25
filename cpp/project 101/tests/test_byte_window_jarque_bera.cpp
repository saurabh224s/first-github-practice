#include "codec/byte_window_jarque_bera.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <span>

namespace {
int checks = 0;
void check(bool condition, const char* message) {
    ++checks;
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}
bool near(double a, double b, double eps = 1e-9) {
    return std::abs(a - b) <= eps;
}
}

int main() {
    using codec::build_position_index;
    {
        constexpr std::array<std::uint8_t, 4> a{0, 0, 0, 1};
        const auto index = build_position_index(a);
        const auto r = codec::byte_jarque_bera_in_window(index, 0, a.size());
        check(r.has_value(), "positive-tail sample is defined");
        check(r->count == 4, "sample count");
        check(near(r->skewness, 1.1547005383792515), "sample skewness");
        check(near(r->excess_kurtosis, -2.0/3.0), "sample excess kurtosis");
        check(near(r->statistic, 26.0/27.0), "Jarque-Bera formula");
        check(near(r->asymptotic_p_value, std::exp(-13.0/27.0)), "df2 upper-tail probability");
    }
    {
        constexpr std::array<std::uint8_t, 4> a{0, 1, 2, 3};
        const auto index = build_position_index(a);
        const auto r = codec::byte_jarque_bera_in_window(index, 0, 4);
        check(r.has_value(), "symmetric sample defined");
        check(near(r->skewness, 0.0), "symmetric skewness");
        check(r->statistic > 0.0, "kurtosis contributes to statistic");
    }
    {
        constexpr std::array<std::uint8_t, 6> a{1, 1, 2, 2, 3, 3};
        const auto index = build_position_index(a);
        const auto r = codec::byte_jarque_bera_in_window(index, 1, 5);
        check(r.has_value() && r->count == 4, "subwindow");
    }
    {
        constexpr std::array<std::uint8_t, 4> a{9, 9, 9, 9};
        const auto index = build_position_index(a);
        check(!codec::byte_jarque_bera_in_window(index, 0, 4), "constant window undefined");
        check(!codec::byte_jarque_bera_in_window(index, 2, 2), "empty window");
        check(!codec::byte_jarque_bera_in_window(index, 3, 1), "reversed window");
        check(!codec::byte_jarque_bera_in_window(index, 8, 12), "data-free window");
    }
    {
        constexpr std::array<std::uint8_t, 4> a{0, 255, 0, 255};
        const auto index = build_position_index(a);
        const auto r = codec::byte_jarque_bera_in_window(index, 0, 4);
        check(r.has_value(), "unsigned byte extremes");
        check(near(r->skewness, 0.0), "extreme-value symmetry");
        check(std::isfinite(r->statistic), "finite extreme statistic");
        check(r->asymptotic_p_value >= 0.0 && r->asymptotic_p_value <= 1.0,
              "probability range");
    }
    {
        constexpr std::array<std::uint8_t, 5> a{2, 2, 3, 4, 5};
        const auto index = build_position_index(a);
        const auto full = codec::byte_jarque_bera_in_window(index, 0, 5);
        const auto extended = codec::byte_jarque_bera_in_window(index, 0, 500);
        check(full && extended && near(full->statistic, extended->statistic),
              "end beyond input clamps to available bytes");
        check(codec::byte_jarque_bera_in_window(index, 0,
              std::numeric_limits<std::size_t>::max()).has_value(),
              "large end still has observations");
    }
    {
        const std::array<std::uint8_t, 0> empty{};
        const auto index = build_position_index(std::span<const std::uint8_t>{empty});
        check(!codec::byte_jarque_bera_in_window(index, 0, 10), "empty input");
    }
    std::cout << "ByteWindowJarqueBera: " << checks << " checks passed\n";
    return 0;
}
