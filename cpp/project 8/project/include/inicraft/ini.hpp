#pragma once
#include <cstddef>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
namespace inicraft {
struct Diagnostic { std::size_t line; std::string message; };
struct Document {
    std::map<std::string, std::map<std::string, std::string>> sections;
    std::vector<Diagnostic> diagnostics;
    [[nodiscard]] std::optional<std::string> get(std::string_view section, std::string_view key) const;
};
[[nodiscard]] Document parse(std::string_view input);
}
