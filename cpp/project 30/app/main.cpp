#include "runpack/rle.hpp"
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>
int main(int argc, char** argv) {
    if (argc != 3 || (std::string(argv[1]) != "encode" && std::string(argv[1]) != "decode")) {
        std::cerr << "usage: runpack_cli encode|decode INPUT_FILE| -\n";
        return 2;
    }
    std::vector<std::uint8_t> input;
    if (std::string(argv[2]) == "-") {
        for (std::istreambuf_iterator<char> it(std::cin), end; it != end; ++it)
            input.push_back(static_cast<std::uint8_t>(static_cast<unsigned char>(*it)));
    } else {
        std::ifstream file(argv[2], std::ios::binary);
        if (!file) { std::cerr << "error: cannot open input file\n"; return 2; }
        for (std::istreambuf_iterator<char> it(file), end; it != end; ++it)
            input.push_back(static_cast<std::uint8_t>(static_cast<unsigned char>(*it)));
        if (file.bad()) { std::cerr << "error: input read failed\n"; return 2; }
    }
    if (std::string(argv[1]) == "encode") {
        const auto encoded = runpack::encode(input);
        std::cout.write(reinterpret_cast<const char*>(encoded.data()), static_cast<std::streamsize>(encoded.size()));
    } else {
        std::vector<std::uint8_t> decoded;
        if (!runpack::decode(input, decoded)) { std::cerr << "error: malformed RLE stream\n"; return 2; }
        std::cout.write(reinterpret_cast<const char*>(decoded.data()), static_cast<std::streamsize>(decoded.size()));
    }
    if (!std::cout) { std::cerr << "error: output write failed\n"; return 2; }
    return 0;
}
