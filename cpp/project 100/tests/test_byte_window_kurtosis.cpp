#include "codec/byte_position_select.hpp"
#include "codec/byte_window_kurtosis.hpp"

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

bool near(const double actual, const double expected) {
    return std::abs(actual - expected) < 1e-9;
}
}  // namespace

int main() {
    constexpr std::array<std::uint8_t, 4> symmetric{1, 2, 3, 4};
    const auto symmetric_index = codec::build_position_index(symmetric);
    const auto symmetric_result =
        codec::byte_kurtosis_in_window(symmetric_index, 0, 4);
    check(symmetric_result.has_value(), "symmetric result");
    check(symmetric_result->count == 4, "symmetric count");
    check(near(symmetric_result->mean, 2.5), "symmetric mean");
    check(near(symmetric_result->population_variance, 1.25),
          "symmetric variance");
    check(near(symmetric_result->population_fourth_central_moment, 2.5625),
          "symmetric fourth moment");
    check(symmetric_result->standardized_excess_kurtosis.has_value(),
          "symmetric coefficient exists");
    check(near(*symmetric_result->standardized_excess_kurtosis, -1.36),
          "symmetric excess kurtosis");

    constexpr std::array<std::uint8_t, 4> right_tail{0, 0, 0, 1};
    const auto right_index = codec::build_position_index(right_tail);
    const auto right =
        codec::byte_kurtosis_in_window(right_index, 0, right_tail.size());
    check(right && right->count == 4, "right-tail count");
    check(near(right->mean, 0.25), "right-tail mean");
    check(near(right->population_variance, 0.1875), "right-tail variance");
    check(near(right->population_fourth_central_moment, 0.08203125),
          "right-tail fourth moment");
    check(right && right->standardized_excess_kurtosis.has_value(),
          "right-tail coefficient exists");
    check(near(*right->standardized_excess_kurtosis, -2.0 / 3.0),
          "right-tail excess kurtosis");

    constexpr std::array<std::uint8_t, 4> two_level{0, 0, 255, 255};
    const auto two_level_index = codec::build_position_index(two_level);
    const auto two_level_result =
        codec::byte_kurtosis_in_window(two_level_index, 0, 4);
    check(two_level_result &&
              near(*two_level_result->standardized_excess_kurtosis, -2.0),
          "two-level distribution");

    constexpr std::array<std::uint8_t, 4> constant{42, 42, 42, 42};
    const auto constant_index = codec::build_position_index(constant);
    const auto constant_result =
        codec::byte_kurtosis_in_window(constant_index, 0, 4);
    check(constant_result &&
              near(constant_result->population_variance, 0.0),
          "constant variance zero");
    check(constant_result &&
              !constant_result->standardized_excess_kurtosis,
          "constant excess kurtosis undefined");

    constexpr std::array<std::uint8_t, 1> singleton{255};
    const auto singleton_index = codec::build_position_index(singleton);
    const auto singleton_result =
        codec::byte_kurtosis_in_window(singleton_index, 0, 1);
    check(singleton_result &&
              !singleton_result->standardized_excess_kurtosis,
          "singleton excess kurtosis undefined");

    const auto partial =
        codec::byte_kurtosis_in_window(symmetric_index, 1, 4);
    check(partial && partial->count == 3, "partial window count");
    check(near(partial->mean, 3.0), "partial window mean");
    check(near(*partial->standardized_excess_kurtosis, -1.5),
          "partial window kurtosis");

    const auto clamped =
        codec::byte_kurtosis_in_window(symmetric_index, 2, 100);
    check(clamped && clamped->count == 2, "end clamps to input");
    check(!codec::byte_kurtosis_in_window(symmetric_index, 2, 2),
          "empty window");
    check(!codec::byte_kurtosis_in_window(symmetric_index, 3, 1),
          "reversed window");
    check(!codec::byte_kurtosis_in_window(symmetric_index, 100, 200),
          "out-of-range window");

    constexpr std::array<std::uint8_t, 4> translated{11, 12, 13, 14};
    const auto translated_index = codec::build_position_index(translated);
    const auto translated_result =
        codec::byte_kurtosis_in_window(translated_index, 0, 4);
    check(translated_result &&
              near(*translated_result->standardized_excess_kurtosis, -1.36),
          "translation invariance");

    constexpr std::array<std::uint8_t, 4> extremes{0, 0, 255, 255};
    const auto extremes_index = codec::build_position_index(extremes);
    const auto extremes_result =
        codec::byte_kurtosis_in_window(extremes_index, 0, 4);
    check(extremes_result && near(extremes_result->mean, 127.5),
          "unsigned byte extremes");
    check(extremes_result &&
              near(*extremes_result->standardized_excess_kurtosis, -2.0),
          "unsigned extremes kurtosis");

    constexpr std::array<std::uint8_t, 0> empty{};
    const auto empty_index = codec::build_position_index(empty);
    check(!codec::byte_kurtosis_in_window(empty_index, 0, 0),
          "empty input");

    std::cout << checks << " checks passed\n";
}
