#include "globscout/glob.hpp"

#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "usage: globscout-cli PATTERN CANDIDATE...\n";
        return 2;
    }
    try {
        const std::string pattern = argv[1];
        for (int i = 2; i < argc; ++i) {
            const std::string candidate = argv[i];
            std::cout << (globscout::matches(pattern, candidate) ? "MATCH " : "NO_MATCH ")
                      << candidate << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << "globscout: " << error.what() << '\n';
        return 2;
    }
    return 0;
}
