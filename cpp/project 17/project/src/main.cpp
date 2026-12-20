#include "hexcodec/hexcodec.hpp"
#include <exception>
#include <iostream>
#include <string>
int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: hexcodec-cli <encode|decode> <text-or-hex>\n";
        return 2;
    }
    try {
        const std::string mode(argv[1]);
        const std::string input(argv[2]);
        if (mode == "encode") std::cout << hexcodec::encode(input) << '\n';
        else if (mode == "decode") std::cout << hexcodec::decode(input) << '\n';
        else {
            std::cerr << "Mode must be encode or decode.\n";
            return 2;
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "hexcodec: " << error.what() << '\n';
        return 2;
    }
}
