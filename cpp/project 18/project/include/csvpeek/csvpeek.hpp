#pragma once
#include <istream>
#include <string>
#include <vector>
namespace csvpeek {
using Row = std::vector<std::string>;
struct ParseError {
    std::size_t line;
    std::string message;
};
struct Result {
    std::vector<Row> rows;
    ParseError error;
    bool ok{true};
};
Result parse(std::istream& input);
}
