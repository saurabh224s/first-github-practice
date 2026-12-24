#include "select/byte_top_k.hpp"
#include <cstdlib>
#include <iostream>
#include <vector>
#define CHECK(expr) do { if (!(expr)) { std::cerr << "FAIL: " #expr << '\n'; return EXIT_FAILURE; } ++checks; } while (false)
int main() {
    int checks = 0;
    CHECK((byte_top_k::largest({7,2,9,1,9,4}, 3) == std::vector<std::uint8_t>{9,9,7}));
    CHECK((byte_top_k::largest({1,2,3}, 0).empty()));
    CHECK((byte_top_k::largest({1,2,3}, 9) == std::vector<std::uint8_t>{3,2,1}));
    CHECK((byte_top_k::largest({}, 2).empty()));
    CHECK((byte_top_k::largest({255,0,128}, 2) == std::vector<std::uint8_t>{255,128}));
    std::cout << checks << " checks passed\n";
}
