#include "semverkit/semver.hpp"
#include <cstdlib>
#include <iostream>
void check(bool ok, const char* message) { if (!ok) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); } }
int main() {
    using semverkit::parse; using semverkit::compare;
    auto stable=parse("1.2.3"); check(stable.has_value(),"parse stable");
    check(!parse("01.2.3"),"reject leading zero core");
    check(!parse("1.2"),"reject missing patch");
    check(!parse("1.2.3-01"),"reject leading zero numeric prerelease");
    check(!parse("1.2.3-alpha..one"),"reject empty prerelease identifier");
    check(!parse("1.2.3+meta+again"),"reject repeated build separator");
    check(compare(*parse("1.0.0-alpha"),*parse("1.0.0")) < 0,"release outranks prerelease");
    check(compare(*parse("1.0.0-alpha.2"),*parse("1.0.0-alpha.10")) < 0,"numeric prerelease ordering");
    check(compare(*parse("1.0.0-alpha"),*parse("1.0.0-alpha.1")) < 0,"shorter prerelease list first");
    check(compare(*parse("2.0.0"),*parse("1.99.99")) > 0,"major ordering");
    check(compare(*parse("1.2.3+one"),*parse("1.2.3+two")) == 0,"build metadata ignored");
    check(compare(*parse("1.2.3-rc.1"),*parse("1.2.3-rc.beta")) < 0,"numeric identifiers rank below text");
    std::cout << "all SemVerKit tests passed\n";
}
