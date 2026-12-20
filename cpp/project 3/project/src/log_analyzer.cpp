#include "loglens/log_analyzer.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>
namespace loglens {
namespace {
std::string lower(std::string value) { std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); }); return value; }
int rank(Severity s) { switch (s) { case Severity::debug: return 0; case Severity::info: return 1; case Severity::warning: return 2; case Severity::error: return 3; case Severity::unknown: return -1; } return -1; }
}
std::string to_string(Severity s) { switch (s) { case Severity::debug: return "DEBUG"; case Severity::info: return "INFO"; case Severity::warning: return "WARNING"; case Severity::error: return "ERROR"; case Severity::unknown: return "UNKNOWN"; } return "UNKNOWN"; }
Severity parse_severity(const std::string& value) { const auto v = lower(value); if (v == "debug") return Severity::debug; if (v == "info") return Severity::info; if (v == "warning" || v == "warn") return Severity::warning; if (v == "error") return Severity::error; return Severity::unknown; }
Report analyze(const std::filesystem::path& file, const Filter& filter) {
 std::ifstream input(file); if (!input) throw std::runtime_error("cannot open log file: " + file.string());
 Report report; std::string line; std::size_t number = 0; const auto needle = lower(filter.contains);
 while (std::getline(input, line)) { ++number; if (line.empty()) continue; const auto first = line.find(' '); const auto second = first == std::string::npos ? first : line.find(' ', first + 1); if (first == std::string::npos || second == std::string::npos) { ++report.malformed_lines; continue; }
  const auto timestamp = line.substr(0, first); const auto severity = parse_severity(line.substr(first + 1, second - first - 1)); if (severity == Severity::unknown) { ++report.malformed_lines; continue; } ++report.total_lines; const auto message = line.substr(second + 1);
  if (rank(severity) >= rank(filter.minimum) && (needle.empty() || lower(message).find(needle) != std::string::npos)) report.matches.push_back(Entry{number, severity, timestamp, message});
 }
 return report;
}
}
