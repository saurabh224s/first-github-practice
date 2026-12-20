#include "inicraft/ini.hpp"
#include <cstdlib>
#include <iostream>
#include <optional>
void require(bool ok, const char* message) { if (!ok) { std::cerr << "FAIL: " << message << '\\n'; std::exit(1); } }
int main() {
    auto d = inicraft::parse("; comment\\r\\nroot = yes\\n[server]\\nport = 8080\\nhost = localhost\\n");
    require(d.diagnostics.empty(), "valid document has no diagnostics");
    require(d.get("", "root") == std::optional<std::string>("yes"), "default section lookup");
    require(d.get("server", "port") == std::optional<std::string>("8080"), "section lookup");
    require(!d.get("server", "missing"), "missing key is absent");
    auto dup = inicraft::parse("[x]\\na=1\\na=2\\n");
    require(dup.diagnostics.size() == 1 && dup.diagnostics[0].line == 3, "duplicate key diagnostic line");
    auto bad = inicraft::parse("[broken\\na=1\\nno separator\\n=empty\\n");
    require(bad.diagnostics.size() == 3, "malformed header, assignment, and key diagnosed");
    auto empty = inicraft::parse("");
    require(empty.diagnostics.empty() && empty.sections.empty(), "empty input accepted");
    auto values = inicraft::parse("[paths]\\nurl=https://example.test/a=b\\nempty=\\n spaced = value with spaces \\n");
    require(values.get("paths", "url") == std::optional<std::string>("https://example.test/a=b"), "only first equals separates value");
    require(values.get("paths", "empty") == std::optional<std::string>(""), "empty value supported");
    require(values.get("paths", "spaced") == std::optional<std::string>("value with spaces"), "trim key and value");
    std::cout << "All IniCraft tests passed\\n";
}
