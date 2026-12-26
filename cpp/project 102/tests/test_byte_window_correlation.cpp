#include "codec/byte_window_correlation.hpp"

#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string_view>

namespace {
int checks = 0;
void check(const bool condition, const std::string_view name) {
    ++checks;
    if (!condition) {
        std::cerr << "FAIL: " << name << '\n';
        std::exit(1);
    }
}
bool near(const double a, const double b) {
    return std::abs(a - b) < 1e-9;
}
}

int main() {
    constexpr std::array<std::uint8_t, 5> x{10, 20, 30, 40, 50};
    constexpr std::array<std::uint8_t, 5> same_direction{15, 25, 35, 45, 55};
    const auto positive = codec::byte_window_correlation(x, same_direction);
    check(positive.has_value(), "positive result exists");
    check(positive->count == 5, "positive count");
    check(near(positive->left_mean, 30.0), "left mean");
    check(near(positive->right_mean, 35.0), "right mean");
    check(near(positive->population_covariance, 200.0), "positive covariance");
    check(near(positive->left_population_variance, 200.0), "left variance");
    check(near(positive->right_population_variance, 200.0), "right variance");
    check(positive->pearson_correlation.has_value(), "positive coefficient exists");
    check(near(*positive->pearson_correlation, 1.0), "perfect positive correlation");

    constexpr std::array<std::uint8_t, 5> opposite{50, 40, 30, 20, 10};
    const auto negative = codec::byte_window_correlation(x, opposite);
    check(negative && negative->pearson_correlation, "negative coefficient exists");
    check(near(*negative->pearson_correlation, -1.0), "perfect negative correlation");
    check(near(negative->population_covariance, -200.0), "negative covariance");

    constexpr std::array<std::uint8_t, 5> constant{7, 7, 7, 7, 7};
    const auto flat_left = codec::byte_window_correlation(constant, x);
    check(flat_left.has_value(), "constant left result exists");
    check(near(flat_left->left_population_variance, 0.0), "constant left variance");
    check(!flat_left->pearson_correlation, "constant left correlation undefined");
    const auto flat_right = codec::byte_window_correlation(x, constant);
    check(flat_right && !flat_right->pearson_correlation,
          "constant right correlation undefined");

    constexpr std::array<std::uint8_t, 4> independent_shape{0, 1, 0, 1};
    constexpr std::array<std::uint8_t, 4> alternating{1, 0, 1, 0};
    const auto inverse = codec::byte_window_correlation(
        independent_shape, alternating);
    check(inverse && inverse->pearson_correlation, "alternating result exists");
    check(near(*inverse->pearson_correlation, -1.0), "alternating inverse");

    constexpr std::array<std::uint8_t, 2> two_a{0, 255};
    constexpr std::array<std::uint8_t, 2> two_b{255, 0};
    const auto extremes = codec::byte_window_correlation(two_a, two_b);
    check(extremes && extremes->pearson_correlation, "byte extremes result");
    check(near(*extremes->pearson_correlation, -1.0), "byte extremes correlation");

    constexpr std::array<std::uint8_t, 1> one{1};
    check(!codec::byte_window_correlation(one, one), "single pair rejected");
    constexpr std::array<std::uint8_t, 0> empty{};
    check(!codec::byte_window_correlation(empty, empty), "empty inputs rejected");
    constexpr std::array<std::uint8_t, 3> mismatch{1, 2, 3};
    check(!codec::byte_window_correlation(x, mismatch), "unequal lengths rejected");

    std::cout << checks << " checks passed\n";
}
