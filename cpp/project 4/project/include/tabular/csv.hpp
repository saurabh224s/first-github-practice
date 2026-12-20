#pragma once
#include <cstddef>
#include <istream>
#include <optional>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>
namespace tabular {
struct CsvTable { std::vector<std::string> header; std::vector<std::vector<std::string>> rows; };
struct ParseError { std::size_t record{0}; std::string message; };
struct ParseResult {
    std::optional<CsvTable> table;
    std::optional<ParseError> error;
    [[nodiscard]] explicit operator bool() const noexcept { return table.has_value(); }
};
[[nodiscard]] ParseResult parse_csv(std::istream& input);
[[nodiscard]] bool write_csv(const CsvTable& table, std::ostream& output);
[[nodiscard]] std::optional<std::size_t> find_column(const CsvTable& table, std::string_view name);
[[nodiscard]] CsvTable filter_equals(const CsvTable& table, std::size_t column, std::string_view value);
} // namespace tabular
