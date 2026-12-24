#include "stat/byte_median.hpp"
#include <iomanip>
#include <iostream>
#include <vector>
int main() {
    const std::vector<std::uint8_t> sample{10, 2, 8, 4, 6, 12};
    const auto result = byte_median::median(sample);
    if (!result) { std::cerr << "median is undefined for empty input\n"; return 1; }
    std::cout << "median=" << std::fixed << std::setprecision(1) << *result << '\n';
}
