#include "semverkit/semver.hpp"
#include <iostream>
int main(int argc, char* argv[]) {
    if (argc != 3) { std::cerr << "usage: semverkit-cli <version-a> <version-b>\n"; return 2; }
    const auto a=semverkit::parse(argv[1]), b=semverkit::parse(argv[2]);
    if (!a || !b) { std::cerr << "semverkit: invalid semantic version\n"; return 2; }
    const int c=semverkit::compare(*a,*b);
    std::cout << (c < 0 ? "less" : c > 0 ? "greater" : "equal") << '\n';
    return 0;
}
