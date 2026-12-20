#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace cidrcalc {

struct CidrBlock {
    std::uint32_t address{};
    unsigned prefix{};
};

bool parse(std::string_view text, CidrBlock& result, std::string& error);
std::uint32_t network_address(const CidrBlock& block) noexcept;
std::uint32_t broadcast_address(const CidrBlock& block) noexcept;
bool contains(const CidrBlock& block, std::string_view ipv4) noexcept;
std::uint64_t usable_hosts(const CidrBlock& block) noexcept;
std::string format_ipv4(std::uint32_t address);

}  // namespace cidrcalc
