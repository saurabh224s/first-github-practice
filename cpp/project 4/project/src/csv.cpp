#include "tabular/csv.hpp"
#include <utility>
namespace tabular {
namespace {
ParseResult failure(std::size_t record, std::string message) { return {std::nullopt, ParseError{record, std::move(message)}}; }
void write_field(std::string_view field, std::ostream& output) {
    const bool quote = field.find_first_of(",\"\r\n") != std::string_view::npos;
    if (!quote) { output << field; return; }
    output.put('"');
    for (const char ch : field) { if (ch == '"') output.put('"'); output.put(ch); }
    output.put('"');
}
}
ParseResult parse_csv(std::istream& input) {
    CsvTable table;
    std::vector<std::string> record;
    std::string field;
    bool quoted = false, after_quote = false, record_started = false;
    std::size_t record_number = 1;
    char ch = '\0';
    while (input.get(ch)) {
        record_started = true;
        if (quoted) {
            if (ch == '"') {
                if (input.peek() == '"') { input.get(ch); field.push_back('"'); }
                else { quoted = false; after_quote = true; }
            } else field.push_back(ch);
            continue;
        }
        if (after_quote && ch != ',' && ch != '\n' && ch != '\r')
            return failure(record_number, "unexpected character after closing quote");
        if (ch == '"') {
            if (!field.empty() || after_quote) return failure(record_number, "quote inside an unquoted field");
            quoted = true; after_quote = false;
        } else if (ch == ',') {
            record.push_back(std::move(field)); field.clear(); after_quote = false;
        } else if (ch == '\n' || ch == '\r') {
            if (ch == '\r' && input.peek() == '\n') input.get(ch);
            record.push_back(std::move(field)); field.clear(); after_quote = false;
            if (table.header.empty()) table.header = std::move(record);
            else {
                if (record.size() != table.header.size()) return failure(record_number, "record has a different number of fields than the header");
                table.rows.push_back(std::move(record));
            }
            record.clear(); ++record_number; record_started = false;
        } else field.push_back(ch);
    }
    if (quoted) return failure(record_number, "unterminated quoted field");
    if (input.bad()) return failure(record_number, "I/O error while reading input");
    if (record_started || !field.empty() || !record.empty()) {
        record.push_back(std::move(field));
        if (table.header.empty()) table.header = std::move(record);
        else {
            if (record.size() != table.header.size()) return failure(record_number, "record has a different number of fields than the header");
            table.rows.push_back(std::move(record));
        }
    }
    if (table.header.empty()) return failure(1, "CSV input is empty");
    return {std::move(table), std::nullopt};
}
bool write_csv(const CsvTable& table, std::ostream& output) {
    const auto write_record = [&output](const std::vector<std::string>& record) {
        for (std::size_t i = 0; i < record.size(); ++i) { if (i != 0) output.put(','); write_field(record[i], output); }
        output.put('\n');
    };
    write_record(table.header);
    for (const auto& row : table.rows) write_record(row);
    return static_cast<bool>(output);
}
std::optional<std::size_t> find_column(const CsvTable& table, std::string_view name) {
    for (std::size_t i = 0; i < table.header.size(); ++i) if (table.header[i] == name) return i;
    return std::nullopt;
}
CsvTable filter_equals(const CsvTable& table, std::size_t column, std::string_view value) {
    CsvTable filtered{table.header, {}};
    if (column >= table.header.size()) return filtered;
    for (const auto& row : table.rows) if (row[column] == value) filtered.rows.push_back(row);
    return filtered;
}
} // namespace tabular
