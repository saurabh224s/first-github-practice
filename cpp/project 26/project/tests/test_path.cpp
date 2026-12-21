#include "pathweave/path.hpp"

#include <cstdlib>
#include <iostream>
#include <string_view>

namespace {
int failures = 0;
void expect(std::string_view input, bool ok, std::string_view expected) {
    const auto result = pathweave::normalize_relative_path(input);
    if (result.ok != ok || (ok && result.path != expected)) {
        std::cerr << "FAIL input=[" << input << "] got ok=" << result.ok
                  << " path=[" << result.path << "] error=[" << result.error << "]\\n";
        ++failures;
    }
}
}

int main() {
    expect("docs/./guide//intro.md", true, "docs/guide/intro.md");
    expect("src\\\\lib\\\\..\\\\main.cpp", true, "src/main.cpp");
    expect("a/b/../../c", true, "c");
    expect("", true, ".");
    expect("././", true, ".");
    expect("a/..", true, ".");
    expect("../secret", false, "");
    expect("a/../../secret", false, "");
    expect("/etc/passwd", false, "");
    expect("C:\\\\temp\\\\file", false, "");
    expect("\\\\\\\\server\\\\share", false, "");
    expect(std::string_view("safe\\0evil", 9), false, "");
    expect("folder/name.txt", true, "folder/name.txt");

    if (failures != 0) {
        std::cerr << failures << " test(s) failed\\n";
        return EXIT_FAILURE;
    }
    std::cout << "all PathWeave tests passed\\n";
    return EXIT_SUCCESS;
}
