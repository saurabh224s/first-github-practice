#include "filestamp.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: filestamp <file|->\nUse '-' to read standard input.\n";
        return 2;
    }
    try {
        if (std::string(argv[1]) == "-") {
            const auto digest = filestamp::fingerprint(std::cin);
            std::cout << filestamp::to_hex(digest.hash) << "  " << digest.bytes << " bytes  stdin\n";
            return 0;
        }
        std::ifstream file(argv[1], std::ios::binary);
        if (!file) {
            std::cerr << "filestamp: cannot open '" << argv[1] << "'\n";
            return 2;
        }
        const auto digest = filestamp::fingerprint(file);
        std::cout << filestamp::to_hex(digest.hash) << "  " << digest.bytes << " bytes  " << argv[1] << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "filestamp: " << error.what() << '\n';
        return 1;
    }
}
