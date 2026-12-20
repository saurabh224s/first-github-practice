#include "hexaview/hexaview.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
namespace hexaview {
FileInfo inspect_file(const std::filesystem::path& path) {
    std::error_code ec;
    if (!std::filesystem::exists(path, ec) || ec) throw std::runtime_error("file does not exist: " + path.string());
    if (!std::filesystem::is_regular_file(path, ec) || ec) throw std::runtime_error("path is not a regular file: " + path.string());
    const auto size = std::filesystem::file_size(path, ec);
    if (ec) throw std::runtime_error("cannot read file size: " + ec.message());
    return {size, path.extension().string()};
}
std::vector<std::uint8_t> read_bytes(const std::filesystem::path& path, std::size_t limit) {
    const auto info = inspect_file(path);
    if (info.size > limit) throw std::runtime_error("file exceeds read limit of " + std::to_string(limit) + " bytes");
    std::ifstream input(path, std::ios::binary);
    if (!input) throw std::runtime_error("cannot open file: " + path.string());
    std::vector<std::uint8_t> bytes;
    bytes.reserve(static_cast<std::size_t>(info.size));
    char ch{};
    while (input.get(ch)) bytes.push_back(static_cast<std::uint8_t>(static_cast<unsigned char>(ch)));
    if (!input.eof()) throw std::runtime_error("error while reading file: " + path.string());
    return bytes;
}
std::string format_hex(const std::vector<std::uint8_t>& bytes, std::size_t base_offset, std::size_t width) {
    if (width == 0 || width > 64) throw std::invalid_argument("display width must be between 1 and 64");
    std::ostringstream out;
    for (std::size_t i = 0; i < bytes.size(); i += width) {
        out << std::hex << std::setfill('0') << std::setw(8) << (base_offset + i) << "  ";
        const auto end = std::min(bytes.size(), i + width);
        for (std::size_t j = i; j < i + width; ++j) {
            if (j < end) out << std::setw(2) << static_cast<unsigned int>(bytes[j]) << ' ';
            else out << "   ";
        }
        out << " |";
        for (std::size_t j = i; j < end; ++j) {
            const auto c = bytes[j];
            out << (std::isprint(static_cast<unsigned char>(c)) != 0 ? static_cast<char>(c) : '.');
        }
        out << "|\n";
    }
    return out.str();
}
std::optional<std::size_t> find_pattern(const std::vector<std::uint8_t>& bytes, const std::vector<std::uint8_t>& pattern) {
    if (pattern.empty()) throw std::invalid_argument("search pattern cannot be empty");
    const auto it = std::search(bytes.begin(), bytes.end(), pattern.begin(), pattern.end());
    if (it == bytes.end()) return std::nullopt;
    return static_cast<std::size_t>(std::distance(bytes.begin(), it));
}
std::vector<std::uint8_t> parse_hex_pattern(const std::string& text) {
    std::string compact;
    for (const unsigned char c : text) {
        if (std::isspace(c) != 0 || c == ':' || c == '-') continue;
        if (std::isxdigit(c) == 0) throw std::invalid_argument("pattern contains a non-hexadecimal character");
        compact.push_back(static_cast<char>(c));
    }
    if (compact.empty() || compact.size() % 2 != 0) throw std::invalid_argument("pattern must contain complete byte pairs");
    std::vector<std::uint8_t> result;
    result.reserve(compact.size() / 2);
    for (std::size_t i = 0; i < compact.size(); i += 2) {
        const auto byte = static_cast<unsigned int>(std::stoul(compact.substr(i, 2), nullptr, 16));
        result.push_back(static_cast<std::uint8_t>(byte));
    }
    return result;
}
}
