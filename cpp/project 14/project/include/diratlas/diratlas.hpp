#pragma once
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
namespace diratlas {
struct Report {
    std::uint64_t files{};
    std::uint64_t directories{};
    std::uint64_t bytes{};
    std::map<std::string, std::uint64_t> extensions;
};
Report inspect(const std::filesystem::path& root, bool recursive);
}
