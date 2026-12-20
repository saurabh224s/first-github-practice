#include "tabular/csv.hpp"
#include <fstream>
#include <iostream>
#include <string>
namespace {
void usage() {
    std::cerr << "Usage:\n  tabularforge inspect <file.csv>\n  tabularforge filter <file.csv> <column> <exact-value> [output.csv]\n";
}
}
int main(int argc, char* argv[]) {
    if (argc < 3) { usage(); return 2; }
    const std::string command = argv[1], input_path = argv[2];
    std::ifstream input(input_path, std::ios::binary);
    if (!input) { std::cerr << "Error: cannot open input file: " << input_path << '\n'; return 1; }
    const auto parsed = tabular::parse_csv(input);
    if (!parsed) { std::cerr << "CSV error at record " << parsed.error->record << ": " << parsed.error->message << '\n'; return 1; }
    const auto& table = *parsed.table;
    if (command == "inspect") {
        if (argc != 3) { usage(); return 2; }
        std::cout << "Columns: " << table.header.size() << "\nRows: " << table.rows.size() << '\n';
        for (const auto& name : table.header) std::cout << "- " << name << '\n';
        return 0;
    }
    if (command == "filter") {
        if (argc != 5 && argc != 6) { usage(); return 2; }
        const auto column = tabular::find_column(table, argv[3]);
        if (!column) { std::cerr << "Error: unknown column: " << argv[3] << '\n'; return 1; }
        const auto filtered = tabular::filter_equals(table, *column, argv[4]);
        if (argc == 6) {
            std::ofstream output(argv[5], std::ios::binary);
            if (!output || !tabular::write_csv(filtered, output)) { std::cerr << "Error: cannot write output file: " << argv[5] << '\n'; return 1; }
        } else if (!tabular::write_csv(filtered, std::cout)) {
            std::cerr << "Error: failed writing filtered CSV to standard output\n"; return 1;
        }
        std::cerr << "Matched rows: " << filtered.rows.size() << '\n';
        return 0;
    }
    usage(); return 2;
}
