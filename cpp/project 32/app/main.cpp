#include "uricodec/codec.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

int main(int argc, char** argv) {
    if (argc != 3 || (std::string(argv[1]) != "encode" && std::string(argv[1]) != "decode")) {
        std::cerr << "Usage: uricodec_cli <encode|decode> <file|->\n";
        return 2;
    }
    std::string input;
    if (std::string(argv[2]) == "-") {
        input.assign(std::istreambuf_iterator<char>(std::cin), {});
        if (std::cin.bad()) { std::cerr << "error: failed reading stdin\n"; return 2; }
    } else {
        std::ifstream file(argv[2], std::ios::binary);
        if (!file) { std::cerr << "error: cannot open input file\n"; return 2; }
        input.assign(std::istreambuf_iterator<char>(file), {});
        if (file.bad()) { std::cerr << "error: failed reading input file\n"; return 2; }
    }
    if (std::string(argv[1]) == "encode") {
        std::cout << uricodec::encode_component(input);
        return 0;
    }
    std::string output, error;
    if (!uricodec::decode_component(input, output, error)) {
        std::cerr << "error: " << error << '\n';
        return 2;
    }
    std::cout.write(output.data(), static_cast<std::streamsize>(output.size()));
    if (!std::cout) { std::cerr << "error: failed writing output\n"; return 2; }
    return 0;
}
