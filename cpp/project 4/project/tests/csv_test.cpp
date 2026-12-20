#include "tabular/csv.hpp"
#include <cstdlib>
#include <iostream>
#include <sstream>
namespace {
void require(bool condition, const char* message) { if (!condition) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); } }
}
int main() {
    {
        std::istringstream input("name,city\r\nAda,London\r\nGrace,Arlington\r\n");
        const auto result = tabular::parse_csv(input);
        require(static_cast<bool>(result), "parse ordinary CRLF CSV");
        require(result.table->rows.size() == 2, "count data rows");
        require(result.table->rows[1][1] == "Arlington", "preserve field values");
    }
    {
        std::istringstream input("id,note\n1,\"hello, world\"\n2,\"a \"\"quoted\"\" word\"\n3,\"two\nlines\"\n");
        const auto result = tabular::parse_csv(input);
        require(static_cast<bool>(result), "parse quoted commas, escaped quotes and embedded newlines");
        require(result.table->rows[0][1] == "hello, world", "quoted comma");
        require(result.table->rows[1][1] == "a \"quoted\" word", "escaped quote");
        require(result.table->rows[2][1] == "two\nlines", "embedded newline");
    }
    {
        std::istringstream input("a,b\n1\n");
        const auto result = tabular::parse_csv(input);
        require(!result && result.error->record == 2, "reject inconsistent field count with record number");
    }
    {
        std::istringstream input("a\n\"unfinished\n");
        const auto result = tabular::parse_csv(input);
        require(!result && result.error->message == "unterminated quoted field", "reject unterminated quote");
    }
    {
        std::istringstream input("team,city\nA,Pune\nB,Pune\nC,Delhi\n");
        const auto result = tabular::parse_csv(input);
        require(static_cast<bool>(result), "parse filter fixture");
        const auto column = tabular::find_column(*result.table, "city");
        require(column.has_value(), "find named column");
        const auto filtered = tabular::filter_equals(*result.table, *column, "Pune");
        require(filtered.rows.size() == 2, "filter exact value");
        std::ostringstream output;
        require(tabular::write_csv(filtered, output), "write filtered CSV");
        require(output.str() == "team,city\nA,Pune\nB,Pune\n", "round-trip output");
    }
    {
        std::istringstream input("a,b\n1,\"bad\"tail\n");
        const auto result = tabular::parse_csv(input);
        require(!result && result.error->message == "unexpected character after closing quote", "reject text after closing quote");
    }
    {
        std::istringstream input("a,b\n1,unquoted\"quote\n");
        const auto result = tabular::parse_csv(input);
        require(!result && result.error->message == "quote inside an unquoted field", "reject quote inside unquoted field");
    }
    {
        std::istringstream input("");
        const auto result = tabular::parse_csv(input);
        require(!result && result.error->message == "CSV input is empty", "reject empty input");
    }
    std::cout << "All TabularForge tests passed.\n";
}
