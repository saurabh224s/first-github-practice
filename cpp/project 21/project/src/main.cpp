#include "bytesketch/bytesketch.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: bytesketch-cli <file|->\n";
        return 2;
    }
    const std::string path = argv[1];
    if (path == "-") {
        const auto s = bytesketch::analyze(std::cin);
        std::cout << "bytes: " << s.total_bytes << '\n'
                  << "printable_ascii: " << s.printable_ascii << '\n'
                  << "whitespace_ascii: " << s.whitespace_ascii << '\n'
                  << "zero_bytes: " << s.zero_bytes << '\n'
                  << "entropy_bits_per_byte: " << std::fixed
                  << std::setprecision(6) << s.entropy_bits_per_byte << '\n';
        return std::cin.bad() ? 1 : 0;
    }
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        std::cerr << "bytesketch: cannot open '" << path << "'\n";
        return 2;
    }
    const auto s = bytesketch::analyze(file);
    if (file.bad()) {
        std::cerr << "bytesketch: read error for '" << path << "'\n";
        return 1;
    }
    std::cout << "bytes: " << s.total_bytes << '\n'
              << "printable_ascii: " << s.printable_ascii << '\n'
              << "whitespace_ascii: " << s.whitespace_ascii << '\n'
              << "zero_bytes: " << s.zero_bytes << '\n'
              << "entropy_bits_per_byte: " << std::fixed
              << std::setprecision(6) << s.entropy_bits_per_byte << '\n';
    return 0;
}
