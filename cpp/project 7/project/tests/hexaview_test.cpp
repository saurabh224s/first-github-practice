#include "hexaview/hexaview.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
namespace { void require(bool ok, const char* message) { if (!ok) throw std::runtime_error(message); } }
int main() {
    try {
        const auto parsed = hexaview::parse_hex_pattern("DE ad:BE-EF");
        require(parsed == std::vector<std::uint8_t>({0xDE, 0xAD, 0xBE, 0xEF}), "hex parsing failed");
        const std::vector<std::uint8_t> bytes{0x00, 0xDE, 0xAD, 0xBE, 0xEF, 0x41, 0x0A};
        require(hexaview::find_pattern(bytes, parsed) == 1, "pattern search failed");
        require(!hexaview::find_pattern(bytes, {0xFF}), "missing pattern should not match");
        require(hexaview::format_hex({0x41, 0x00}).find("A.") != std::string::npos, "ASCII preview failed");
        bool empty_rejected = false;
        try { (void)hexaview::find_pattern(bytes, {}); } catch (const std::invalid_argument&) { empty_rejected = true; }
        require(empty_rejected, "empty search pattern must be rejected");
        bool odd_rejected = false;
        try { (void)hexaview::parse_hex_pattern("ABC"); } catch (const std::invalid_argument&) { odd_rejected = true; }
        require(odd_rejected, "odd hex digit count must be rejected");
        bool bad_rejected = false;
        try { (void)hexaview::parse_hex_pattern("GG"); } catch (const std::invalid_argument&) { bad_rejected = true; }
        require(bad_rejected, "non-hex character must be rejected");
        const auto temp = std::filesystem::temp_directory_path() / "hexaview-test.bin";
        { std::ofstream out(temp, std::ios::binary); const char data[]{'A', '\0', 'B'}; out.write(data, 3); }
        require(hexaview::inspect_file(temp).size == 3, "file inspection size failed");
        require(hexaview::read_bytes(temp) == std::vector<std::uint8_t>({0x41, 0x00, 0x42}), "binary read failed");
        std::filesystem::remove(temp);
        std::cout << "All HexaView tests passed\n";
        return 0;
    } catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
