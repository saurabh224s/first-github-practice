#include "stats/byte_percentile.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>
int main() {
    int checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { std::cerr << "FAIL: " #expr << '\n'; return 1; } } while (false)
    using bytepercentile::percentile;
    const std::vector<std::uint8_t> values{10,20,30,40,50,60,70,80,90,100};
    CHECK(percentile(values,1)==10);
    CHECK(percentile(values,10)==10);
    CHECK(percentile(values,50)==50);
    CHECK(percentile(values,90)==90);
    CHECK(percentile(values,100)==100);
    CHECK(percentile(std::vector<std::uint8_t>{7},37)==7);
    CHECK(percentile(std::vector<std::uint8_t>{5,5,5,9},75)==5);
    CHECK(percentile(std::vector<std::uint8_t>{0,255},100)==255);
    CHECK(!percentile({},50).has_value());
    auto unchanged=values; (void)percentile(values,70); CHECK(values==unchanged);
    bool low=false,high=false;
    try {(void)percentile(values,0);} catch(const std::invalid_argument&){low=true;}
    try {(void)percentile(values,101);} catch(const std::invalid_argument&){high=true;}
    CHECK(low&&high);
    std::cout << checks << " checks passed\n";
}
