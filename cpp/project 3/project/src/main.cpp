#include "loglens/log_analyzer.hpp"
#include <exception>
#include <iostream>
#include <string>
int main(int argc, char** argv) {
 if (argc < 2 || argc > 6) { std::cerr << "Usage: loglens <file> [--min DEBUG|INFO|WARNING|ERROR] [--contains TEXT]\\n"; return 2; }
 loglens::Filter filter;
 for (int i = 2; i < argc; ++i) { const std::string option = argv[i]; if (option == "--min" && i + 1 < argc) { filter.minimum = loglens::parse_severity(argv[++i]); if (filter.minimum == loglens::Severity::unknown) { std::cerr << "Invalid severity\\n"; return 2; } } else if (option == "--contains" && i + 1 < argc) filter.contains = argv[++i]; else { std::cerr << "Invalid or incomplete option: " << option << '\\n'; return 2; } }
 try { const auto report = loglens::analyze(argv[1], filter); for (const auto& entry : report.matches) std::cout << entry.line_number << ' ' << entry.timestamp << ' ' << loglens::to_string(entry.severity) << ' ' << entry.message << '\\n'; std::cout << "Matched " << report.matches.size() << " of " << report.total_lines << " valid entries; malformed lines: " << report.malformed_lines << '\\n'; }
 catch (const std::exception& error) { std::cerr << "Error: " << error.what() << '\\n'; return 1; }
}
