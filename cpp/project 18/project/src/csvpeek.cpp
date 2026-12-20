#include "csvpeek/csvpeek.hpp"
#include <utility>
namespace csvpeek {
Result parse(std::istream& input) {
    Result result;
    Row row;
    std::string field;
    bool quoted = false;
    bool after_quote = false;
    std::size_t line = 1;
    char ch{};
    while (input.get(ch)) {
        if (quoted) {
            if (ch == '"') {
                if (input.peek() == '"') {
                    input.get(ch);
                    field.push_back('"');
                } else {
                    quoted = false;
                    after_quote = true;
                }
            } else {
                if (ch == '\n') ++line;
                field.push_back(ch);
            }
            continue;
        }
        if (after_quote && ch != ',' && ch != '\n' && ch != '\r') {
            result.ok = false;
            result.error = {line, "unexpected character after closing quote"};
            return result;
        }
        if (ch == '"' && field.empty() && !after_quote) {
            quoted = true;
        } else if (ch == '"') {
            result.ok = false;
            result.error = {line, "quote inside an unquoted field"};
            return result;
        } else if (ch == ',') {
            row.push_back(field);
            field.clear();
            after_quote = false;
        } else if (ch == '\n') {
            if (!field.empty() && field.back() == '\r') field.pop_back();
            row.push_back(field);
            result.rows.push_back(std::move(row));
            row.clear();
            field.clear();
            after_quote = false;
            ++line;
        } else {
            field.push_back(ch);
        }
    }
    if (quoted) {
        result.ok = false;
        result.error = {line, "unterminated quoted field"};
        return result;
    }
    if (input.bad()) {
        result.ok = false;
        result.error = {line, "input read failure"};
        return result;
    }
    if (!field.empty() || !row.empty() || after_quote) {
        row.push_back(field);
        result.rows.push_back(std::move(row));
    }
    return result;
}
}
