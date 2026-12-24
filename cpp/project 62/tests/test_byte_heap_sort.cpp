#include "sort/byte_heap_sort.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

namespace {
int checks = 0;
#define CHECK(condition) do { ++checks; if (!(condition)) { \
    std::cerr << "FAIL line " << __LINE__ << ": " #condition << std::endl; return 1; \
} } while (false)
}

int main() {
    using byte_heap_sort::Order;
    using byte_heap_sort::sort;
    std::vector<std::uint8_t> values{7, 2, 9, 1, 5, 2};
    sort(values);
    CHECK((values == std::vector<std::uint8_t>{1, 2, 2, 5, 7, 9}));
    sort(values, Order::descending);
    CHECK((values == std::vector<std::uint8_t>{9, 7, 5, 2, 2, 1}));

    values.clear();
    sort(values);
    CHECK(values.empty());

    values = {42};
    sort(values);
    CHECK((values == std::vector<std::uint8_t>{42}));

    values = {4, 3, 2, 1};
    sort(values);
    CHECK((values == std::vector<std::uint8_t>{1, 2, 3, 4}));

    values = {0, 255, 128, 0};
    sort(values, Order::descending);
    CHECK((values == std::vector<std::uint8_t>{255, 128, 0, 0}));

    values = {8, 8, 8, 8};
    sort(values);
    CHECK((values == std::vector<std::uint8_t>{8, 8, 8, 8}));

    std::cout << checks << " checks passed" << std::endl;
}
