#include "hexaview/hexaview.hpp"
#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
namespace {
std::size_t number(const char* value, const char* label) {
    try {
        std::size_t used{};
        const auto parsed = std::stoull(value, &used, 10);
        if (value[used] != '\0' || parsed > std::numeric_limits<std::size_t>::max()) throw std::invalid_argument("range");
        return static_cast<std::size_t>(parsed);
    } catch (...) { throw std::invalid_argument(std::string("invalid ") + label + ": " + value); }
}
void usage() {
    std::cout << "HexaView - inspect binary files\n"
              << "Usage:\n  hexaview info <file>\n  hexaview dump <file> [offset] [length]\n  hexaview find <file> <hex-bytes>\n"
              << "Hex patterns accept spaces, colons, or dashes (example: DE AD BE EF).\n";
}
}
int main(int argc, char** argv) {
    try {
        if (argc < 3) { usage(); return argc == 1 ? 0 : 2; }
        const std::string command = argv[1];
        const std::string path = argv[2];
        const auto info = hexaview::inspect_file(path);
        if (command == "info") {
            if (argc != 3) throw std::invalid_argument("info accepts only a file path");
            std::cout << "File: " << path << "\nSize: " << info.size << " bytes\nExtension: " << (info.extension.empty() ? "(none)" : info.extension) << '\n';
        } else if (command == "dump") {
            if (argc > 5) throw std::invalid_argument("dump accepts at most offset and length");
            const auto offset = argc >= 4 ? number(argv[3], "offset") : 0;
            const auto length = argc >= 5 ? number(argv[4], "length") : 256;
            if (offset > info.size) throw std::invalid_argument("offset is beyond end of file");
            const auto bytes = hexaview::read_bytes(path);
            const auto count = std::min(length, bytes.size() - offset);
            std::vector<std::uint8_t> slice(bytes.begin() + static_cast<std::ptrdiff_t>(offset), bytes.begin() + static_cast<std::ptrdiff_t>(offset + count));
            std::cout << hexaview::format_hex(slice, offset);
        } else if (command == "find") {
            if (argc != 4) throw std::invalid_argument("find requires a hexadecimal byte pattern");
            const auto bytes = hexaview::read_bytes(path);
            const auto pattern = hexaview::parse_hex_pattern(argv[3]);
            const auto found = hexaview::find_pattern(bytes, pattern);
            if (!found) { std::cout << "Pattern not found\n"; return 1; }
            std::cout << "Pattern found at offset 0x" << std::hex << *found << " (" << std::dec << *found << ")\n";
        } else { usage(); throw std::invalid_argument("unknown command: " + command); }
        return 0;
    } catch (const std::exception& error) { std::cerr << "error: " << error.what() << '\n'; return 2; }
}
