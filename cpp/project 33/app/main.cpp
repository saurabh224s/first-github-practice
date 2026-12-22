#include "durationkit/duration.hpp"
#include <iostream>
#include <string>
int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: durationkit_cli <duration, e.g. 1h30m15s>\n";
        return 2;
    }
    std::chrono::milliseconds value{};
    std::string error;
    if (!durationkit::parse_duration(argv[1], value, error)) {
        std::cerr << "error: " << error << '\n';
        return 2;
    }
    std::cout << value.count() << " ms (" << durationkit::format_duration(value) << ")\n";
    return 0;
}
