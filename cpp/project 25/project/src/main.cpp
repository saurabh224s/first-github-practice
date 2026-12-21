#include "streamstats.hpp"

#include <charconv>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>

namespace {

bool parse_number(std::string_view token, double& value) {
    if (token.empty()) return false;
    if (token.front() == '+') token.remove_prefix(1);
    if (token.empty()) return false;
    const auto result = std::from_chars(token.data(), token.data() + token.size(), value,
                                        std::chars_format::general);
    return result.ec == std::errc{} && result.ptr == token.data() + token.size() &&
           std::isfinite(value);
}

bool consume(std::istream& input, streamstats::Statistics& stats, std::string& error) {
    std::string line;
    std::size_t line_number = 0;
    while (std::getline(input, line)) {
        ++line_number;
        const auto first = line.find_first_not_of(" \t\r\n\f\v");
        if (first == std::string::npos) continue;
        const auto last = line.find_last_not_of(" \t\r\n\f\v");
        const std::string_view token(line.data() + first, last - first + 1);
        double value = 0.0;
        if (!parse_number(token, value)) {
            error = "line " + std::to_string(line_number) + ": invalid finite number";
            return false;
        }
        try {
            stats.add(value);
        } catch (const std::exception& ex) {
            error = "line " + std::to_string(line_number) + ": " + ex.what();
            return false;
        }
    }
    if (input.bad()) {
        error = "input read failure";
        return false;
    }
    return true;
}

void print(const streamstats::Statistics& stats) {
    std::cout << std::fixed << std::setprecision(6)
              << "count: " << stats.count() << '\n';
    if (stats.count() == 0) {
        std::cout << "mean: n/a\nmin: n/a\nmax: n/a\npopulation_variance: n/a\nsample_variance: n/a\n";
        return;
    }
    std::cout << "mean: " << stats.mean() << '\n'
              << "min: " << stats.minimum() << '\n'
              << "max: " << stats.maximum() << '\n'
              << "population_variance: " << stats.population_variance() << '\n'
              << "sample_variance: ";
    const auto sample = stats.sample_variance();
    if (sample) std::cout << *sample << '\n';
    else std::cout << "n/a\n";
}

} // namespace

int main(int argc, char** argv) {
    if (argc > 2) {
        std::cerr << "usage: streamstats [file]\n";
        return 2;
    }
    streamstats::Statistics stats;
    std::string error;
    if (argc == 2) {
        std::ifstream file(argv[1]);
        if (!file) {
            std::cerr << "cannot open input file: " << argv[1] << '\n';
            return 2;
        }
        if (!consume(file, stats, error)) {
            std::cerr << error << '\n';
            return 2;
        }
    } else if (!consume(std::cin, stats, error)) {
        std::cerr << error << '\n';
        return 2;
    }
    print(stats);
    return 0;
}
