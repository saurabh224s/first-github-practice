#pragma once
#include <array>
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
namespace hashtrail {
using Digest = std::array<std::uint8_t, 32>;
Digest sha256(std::string_view input);
Digest sha256_file(const std::filesystem::path& path);
std::string to_hex(const Digest& digest);
bool is_hex_digest(std::string_view value);
}
