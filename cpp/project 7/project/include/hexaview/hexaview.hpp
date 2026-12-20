#pragma once
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>
namespace hexaview {
struct FileInfo { std::uintmax_t size{}; std::string extension; };
FileInfo inspect_file(const std::filesystem::path& path);
std::vector<std::uint8_t> read_bytes(const std::filesystem::path& path, std::size_t limit = 64U * 1024U * 1024U);
std::string format_hex(const std::vector<std::uint8_t>& bytes, std::size_t base_offset = 0, std::size_t width = 16);
std::optional<std::size_t> find_pattern(const std::vector<std::uint8_t>& bytes, const std::vector<std::uint8_t>& pattern);
std::vector<std::uint8_t> parse_hex_pattern(const std::string& text);
}
