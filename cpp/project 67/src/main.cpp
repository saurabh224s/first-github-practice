#include "stats/byte_quartiles.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> sample{9, 1, 7, 3, 5, 11, 13, 15};
    const auto result = byte_quartiles::summarize(sample);
    if (!result) {
        std::cerr << "no quartiles for empty input\n";
        return 1;
    }

    std::cout << "q1=" << static_cast<unsigned>(result->q1)
              << " median=" << static_cast<unsigned>(result->median)
              << " q3=" << static_cast<unsigned>(result->q3) << '\n';
}
