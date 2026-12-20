#include "inicraft/ini.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
int main(int argc, char** argv) {
    if (argc != 2 && argc != 5) { std::cerr << "Usage: inicraft <file.ini> [--get <section> <key>]\\n"; return 2; }
    std::ifstream file(argv[1], std::ios::binary);
    if (!file) { std::cerr << "Error: cannot open " << argv[1] << '\\n'; return 2; }
    std::string input((std::istreambuf_iterator<char>(file)), {});
    auto doc = inicraft::parse(input);
    for (const auto& d : doc.diagnostics) std::cerr << "line " << d.line << ": " << d.message << '\\n';
    if (!doc.diagnostics.empty()) return 1;
    if (argc == 5) {
        if (std::string(argv[2]) != "--get") { std::cerr << "Error: expected --get\\n"; return 2; }
        auto value = doc.get(argv[3], argv[4]);
        if (!value) { std::cerr << "Error: key not found\\n"; return 1; }
        std::cout << *value << '\\n';
    } else {
        std::size_t count = 0;
        for (const auto& [section, entries] : doc.sections) {
            std::cout << '[' << (section.empty() ? "(default)" : section) << "] " << entries.size() << " keys\\n";
            count += entries.size();
        }
        std::cout << "Valid INI: " << doc.sections.size() << " sections, " << count << " keys\\n";
    }
}
