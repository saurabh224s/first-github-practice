#include "cidrcalc/cidrcalc.hpp"

#include <iostream>
#include <string>

namespace {
int failures = 0;

void check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}
}

int main() {
    cidrcalc::CidrBlock block;
    std::string error;

    check(cidrcalc::parse("192.168.1.130/24", block, error), "parse valid CIDR");
    check(cidrcalc::format_ipv4(cidrcalc::network_address(block)) == "192.168.1.0",
          "calculate network address");
    check(cidrcalc::format_ipv4(cidrcalc::broadcast_address(block)) == "192.168.1.255",
          "calculate broadcast address");
    check(cidrcalc::usable_hosts(block) == 254, "count ordinary usable hosts");
    check(cidrcalc::contains(block, "192.168.1.9"), "detect contained address");
    check(!cidrcalc::contains(block, "192.168.2.9"), "reject outside address");
    check(!cidrcalc::contains(block, "999.1.1.1"), "reject malformed candidate");

    check(cidrcalc::parse("0.0.0.0/0", block, error), "parse /0");
    check(cidrcalc::format_ipv4(cidrcalc::network_address(block)) == "0.0.0.0",
          "calculate /0 network");
    check(cidrcalc::format_ipv4(cidrcalc::broadcast_address(block)) == "255.255.255.255",
          "calculate /0 broadcast");
    check(cidrcalc::usable_hosts(block) == 4294967294ULL, "count /0 usable hosts");

    check(cidrcalc::parse("198.51.100.8/31", block, error), "parse /31");
    check(cidrcalc::usable_hosts(block) == 2, "RFC 3021 /31 usable addresses");
    check(cidrcalc::parse("203.0.113.7/32", block, error), "parse /32");
    check(cidrcalc::usable_hosts(block) == 1, "/32 single address");

    check(!cidrcalc::parse("192.168.1/24", block, error), "reject short IPv4");
    check(!cidrcalc::parse("192.168.1.256/24", block, error), "reject octet above 255");
    check(!cidrcalc::parse("192.168.1.1/33", block, error), "reject prefix above 32");
    check(!cidrcalc::parse("192.168.1.1/-1", block, error), "reject negative prefix");
    check(!cidrcalc::parse("192.168.1.1", block, error), "require slash");
    check(!cidrcalc::parse("192.168.1.1/24/2", block, error), "reject extra slash");

    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }
    std::cout << "All CidrCalc tests passed\n";
    return 0;
}
