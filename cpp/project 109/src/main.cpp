#include "codec/byte_window_error_transitions.hpp"

#include <array>
#include <iomanip>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 6> actual{10, 20, 30, 40, 50, 60};
    constexpr std::array<std::uint8_t, 6> predicted{8, 20, 33, 39, 55, 65};
    const auto result = codec::byte_window_error_transitions(actual, predicted);
    if (!result) {
        std::cerr << "invalid input\n";
        return 1;
    }

    std::cout << "observations=" << result->residuals.size() << '\n'
              << "transitions=" << result->transition_count << '\n';
    constexpr std::array<const char*, 3> names{"negative", "zero", "positive"};
    for (std::size_t row = 0; row < names.size(); ++row) {
        std::cout << names[row] << ':';
        for (std::size_t column = 0; column < names.size(); ++column)
            std::cout << ' ' << names[column] << '=' << result->counts[row][column];
        std::cout << '\n';
    }
    const auto n_to_p = result->probability(codec::ErrorSign::negative,
                                            codec::ErrorSign::positive);
    if (n_to_p)
        std::cout << std::fixed << std::setprecision(6)
                  << "p(negative->positive)=" << *n_to_p << '\n';
}
