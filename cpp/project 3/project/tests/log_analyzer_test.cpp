#include "loglens/log_analyzer.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
namespace { void require(bool condition, const char* message) { if (!condition) throw std::runtime_error(message); } }
int main() {
 const auto path = std::filesystem::temp_directory_path() / "loglens-test.log";
 { std::ofstream out(path); out << "2026-12-20T10:00:00Z INFO service started\\n" << "2026-12-20T10:01:00Z WARNING cache miss\\n" << "2026-12-20T10:02:00Z ERROR database unavailable\\n" << "not-a-valid-record\\n\\n"; }
 const auto all = loglens::analyze(path); require(all.total_lines == 3, "valid line count"); require(all.malformed_lines == 1, "malformed line count"); require(all.matches.size() == 3, "default match count");
 const auto errors = loglens::analyze(path, {loglens::Severity::error, "DATABASE"}); require(errors.matches.size() == 1, "filtered match count"); require(errors.matches.front().line_number == 3, "source line number"); require(loglens::parse_severity("warn") == loglens::Severity::warning, "WARN alias");
 std::filesystem::remove(path); bool threw = false; try { (void)loglens::analyze(path); } catch (const std::runtime_error&) { threw = true; } require(threw, "missing file must throw"); std::cout << "LogLens tests passed\\n";
}
