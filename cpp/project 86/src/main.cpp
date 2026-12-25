#include "codec/byte_multi_search.hpp"

#include <array>
#include <cstdint>
#include <iostream>

int main() {
    constexpr std::array<std::uint8_t, 7> values{1, 2, 2, 2, 5, 8, 13};
    constexpr std::array<std::uint8_t, 5> queries{8, 4, 2, 13, 0};
    const auto results = byte_multi_search::search_many(values, queries);

    for (std::size_t i = 0; i < queries.size(); ++i) {
        std::cout << "query=" << static_cast<unsigned int>(queries[i]) << " index=";
        if (results[i].has_value()) {
            std::cout << *results[i];
        } else {
            std::cout << "not-found";
        }
        std::cout << '\n';
    }
}
