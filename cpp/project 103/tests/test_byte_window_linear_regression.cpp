#include "codec/byte_window_linear_regression.hpp"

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
    constexpr std::array<std::uint8_t, 5> y{15, 25, 35, 45, 55};
    const auto fit = codec::byte_window_linear_regression(x, y);
    check(fit.has_value(), "linear fit exists");
    check(fit->count == 5, "observation count");
    check(near(fit->predictor_mean, 30.0), "predictor mean");
    check(near(fit->response_mean, 35.0), "response mean");
    check(near(fit->slope, 1.0), "unit slope");
    check(near(fit->intercept, 5.0), "intercept");
    check(near(fit->predictor_population_variance, 200.0), "predictor variance");
    check(near(fit->response_population_variance, 200.0), "response variance");
    check(near(fit->population_covariance, 200.0), "covariance");
    check(fit->coefficient_of_determination.has_value(), "R squared exists");
    check(near(*fit->coefficient_of_determination, 1.0), "perfect R squared");

    constexpr std::array<std::uint8_t, 5> descending{55, 45, 35, 25, 15};
    const auto inverse = codec::byte_window_linear_regression(x, descending);
    check(inverse.has_value(), "inverse fit exists");
    check(near(inverse->slope, -1.0), "negative slope");
    check(near(inverse->intercept, 65.0), "negative-fit intercept");
    check(near(*inverse->coefficient_of_determination, 1.0),
          "perfect inverse R squared");

    constexpr std::array<std::uint8_t, 4> constant_y{7, 7, 7, 7};
    constexpr std::array<std::uint8_t, 4> varied_x{1, 2, 3, 4};
    const auto flat_response =
        codec::byte_window_linear_regression(varied_x, constant_y);
    check(flat_response.has_value(), "constant response fit exists");
    check(near(flat_response->slope, 0.0), "constant response slope");
    check(near(flat_response->intercept, 7.0), "constant response intercept");
    check(!flat_response->coefficient_of_determination,
          "constant response R squared undefined");

    constexpr std::array<std::uint8_t, 3> constant_x{9, 9, 9};
    constexpr std::array<std::uint8_t, 3> values{1, 2, 3};
    check(!codec::byte_window_linear_regression(constant_x, values),
          "constant predictor rejected");

    constexpr std::array<std::uint8_t, 2> extremes{0, 255};
    constexpr std::array<std::uint8_t, 2> shifted{10, 20};
    const auto edge = codec::byte_window_linear_regression(extremes, shifted);
    check(edge.has_value(), "unsigned byte extremes accepted");
    check(near(edge->slope, 10.0 / 255.0), "extreme-value slope");

    constexpr std::array<std::uint8_t, 1> one{1};
    check(!codec::byte_window_linear_regression(one, one),
          "single pair rejected");
    constexpr std::array<std::uint8_t, 0> empty{};
    check(!codec::byte_window_linear_regression(empty, empty),
          "empty inputs rejected");
    constexpr std::array<std::uint8_t, 3> mismatch{1, 2, 3};
    check(!codec::byte_window_linear_regression(x, mismatch),
          "unequal lengths rejected");

    std::cout << checks << " checks passed\n";
}
