#include "codec/byte_multi_search.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <vector>

namespace {
int checks = 0;
#define CHECK(...) do { ++checks; if (!(__VA_ARGS__)) { \
    std::cerr << "FAIL line " << __LINE__ << ": " #__VA_ARGS__ << '\\n'; return 1; } \
} while (false)

template <class Function>
bool throws_invalid_argument(Function&& function) {
    try { function(); }
    catch (const std::invalid_argument&) { return true; }
    return false;
}
} // namespace

int main() {
    using Bytes = std::vector<std::uint8_t>;
    using Results = std::vector<std::optional<std::size_t>>;
    using byte_multi_search::search_many;

    CHECK(search_many(Bytes{}, Bytes{}).empty());
    CHECK(search_many(Bytes{}, Bytes{1, 2}) == Results(2));
    CHECK(search_many(Bytes{4}, Bytes{}).empty());
    CHECK(search_many(Bytes{4}, Bytes{4}) == Results{0});
    CHECK(search_many(Bytes{4}, Bytes{3, 5}) == Results(2));
    CHECK(search_many(Bytes{1, 2, 3, 4, 5}, Bytes{1, 3, 5}) == Results{0, 2, 4});
    CHECK(search_many(Bytes{1, 2, 3, 4, 5}, Bytes{0, 6}) == Results(2));
    CHECK(search_many(Bytes{1, 2, 3, 4, 5}, Bytes{4, 2, 3}) == Results{3, 1, 2});
    CHECK(search_many(Bytes{1, 2, 2, 2, 5}, Bytes{2, 2, 2}) == Results{1, 1, 1});
    CHECK(search_many(Bytes{7, 7, 7}, Bytes{7, 7}) == Results{0, 0});
    CHECK(search_many(Bytes{0, 0, 1, 255}, Bytes{0, 255}) == Results{0, 3});
    CHECK(search_many(Bytes{0, 1, 255}, Bytes{128, 254}) == Results(2));
    CHECK(search_many(Bytes{1, 3, 5, 7}, Bytes{7, 1, 5, 3}) == Results{3, 0, 2, 1});
    CHECK(search_many(Bytes{1, 2, 3}, Bytes{2, 2, 1, 2}) == Results{1, 1, 0, 1});
    CHECK(throws_invalid_argument([] { (void)search_many(Bytes{2, 1}, Bytes{1}); }));
    CHECK(throws_invalid_argument([] { (void)search_many(Bytes{1, 3, 2}, Bytes{2, 3}); }));
    CHECK(throws_invalid_argument([] { (void)search_many(Bytes{3, 2, 1}, Bytes{}); }));

    const Bytes values{1, 2, 2, 5};
    const Bytes original_values = values;
    const Bytes queries{5, 2, 1};
    const Bytes original_queries = queries;
    (void)search_many(values, queries);
    CHECK(values == original_values);
    CHECK(queries == original_queries);

    constexpr std::array<std::uint8_t, 4> array_values{1, 2, 2, 5};
    constexpr std::array<std::uint8_t, 3> array_queries{5, 2, 9};
    CHECK(search_many(array_values, array_queries) == Results{3, 1, std::nullopt});

    std::cout << checks << " checks passed\\n";
}
