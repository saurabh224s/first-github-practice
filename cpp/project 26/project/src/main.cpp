#include "pathweave/path.hpp"

#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: pathweave <relative-path>\\n";
        return 2;
    }
    const auto result = pathweave::normalize_relative_path(argv[1]);
    if (!result.ok) {
        std::cerr << "error: " << result.error << '\\n';
        return 2;
    }
    std::cout << result.path << '\\n';
    return 0;
}
