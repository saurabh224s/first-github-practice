#include "codec/byte_run_length.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    const std::vector<std::uint8_t> input{1, 1, 1, 2, 2, 3, 3, 3, 3, 1};
    const auto encoded = byte_run_length::encode(input);
    const auto decoded = byte_run_length::decode(encoded);
    std::cout << "runs=" << encoded.size()
              << " encoded_bytes=" << encoded.size() * 2
              << " round_trip=" << (decoded == input ? "yes" : "no") << '\n';
}
