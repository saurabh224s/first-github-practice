#pragma once
#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>
namespace loglens {
enum class Severity { debug, info, warning, error, unknown };
struct Entry { std::size_t line_number{}; Severity severity{Severity::unknown}; std::string timestamp; std::string message; };
struct Filter { Severity minimum{Severity::debug}; std::string contains; };
struct Report { std::vector<Entry> matches; std::size_t total_lines{}; std::size_t malformed_lines{}; };
std::string to_string(Severity severity);
Severity parse_severity(const std::string& value);
Report analyze(const std::filesystem::path& file, const Filter& filter = {});
}
