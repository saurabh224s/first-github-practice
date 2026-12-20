#include "cidrcalc/cidrcalc.hpp"

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 3) {
        std::cerr << "Usage: cidrcalc-cli <IPv4/prefix> [IPv4-to-check]\n";
        return 2;
    }

    cidrcalc::CidrBlock block;
    std::string error;
    if (!cidrcalc::parse(argv[1], block, error)) {
        std::cerr << "Error: " << error << '\n';
        return 2;
    }

    const auto network = cidrcalc::network_address(block);
    const auto broadcast = cidrcalc::broadcast_address(block);
    const auto total = std::uint64_t{1} << (32U - block.prefix);

    std::cout << "network: " << cidrcalc::format_ipv4(network) << '\n'
              << "broadcast: " << cidrcalc::format_ipv4(broadcast) << '\n'
              << "prefix: /" << block.prefix << '\n'
              << "addresses: " << total << '\n'
              << "usable hosts: " << cidrcalc::usable_hosts(block) << '\n';

    if (argc == 3) {
        std::cout << "contains " << argv[2] << ": "
                  << (cidrcalc::contains(block, argv[2]) ? "yes" : "no") << '\n';
    }
    return 0;
}
