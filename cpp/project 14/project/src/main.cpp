#include "diratlas/diratlas.hpp"
#include <exception>
#include <iostream>
#include <string>
int main(int argc, char** argv) {
    if (argc < 2 || argc > 3) {
        std::cerr << "Usage: diratlas-cli <directory> [--recursive]\n";
        return 2;
    }
    const bool recursive = argc == 3 && std::string(argv[2]) == "--recursive";
    if (argc == 3 && !recursive) {
        std::cerr << "Unknown option: " << argv[2] << '\n';
        return 2;
    }
    try {
        const auto report = diratlas::inspect(argv[1], recursive);
        std::cout << "files: " << report.files << '\n'
                  << "directories: " << report.directories << '\n'
                  << "bytes: " << report.bytes << '\n'
                  << "extensions:\n";
        for (const auto& [extension, count] : report.extensions)
            std::cout << "  " << extension << ": " << count << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "diratlas: " << error.what() << '\n';
        return 1;
    }
}
