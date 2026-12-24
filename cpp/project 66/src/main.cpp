#include "stats/byte_percentile.hpp"
#include <iostream>
#include <vector>
int main() {
    const std::vector<std::uint8_t> values{10,20,30,40,50,60,70,80,90,100};
    const auto p90 = bytepercentile::percentile(values, 90);
    std::cout << "p90=" << static_cast<unsigned>(*p90) << '\n';
}
