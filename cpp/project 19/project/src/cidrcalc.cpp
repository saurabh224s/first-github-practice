#include "cidrcalc/cidrcalc.hpp"

#include <charconv>
#include <system_error>

namespace cidrcalc {
namespace {

bool parse_ipv4(std::string_view text, std::uint32_t& value) {
    std::uint32_t assembled = 0;
    std::size_t start = 0;
    for (unsigned part = 0; part < 4; ++part) {
        const auto end = text.find('.', start);
        if ((part < 3 && end == std::string_view::npos) ||
            (part == 3 && end != std::string_view::npos)) {
            return false;
        }
        const auto stop = end == std::string_view::npos ? text.size() : end;
        const auto token = text.substr(start, stop - start);
        if (token.empty()) return false;
        unsigned octet = 0;
        const auto parsed = std::from_chars(token.data(), token.data() + token.size(), octet);
        if (parsed.ec != std::errc{} || parsed.ptr != token.data() + token.size() || octet > 255) {
            return false;
        }
        assembled = (assembled << 8U) | octet;
        start = stop + 1;
    }
    value = assembled;
    return true;
}

std::uint32_t mask_for(unsigned prefix) noexcept {
    return prefix == 0 ? 0U : (0xFFFFFFFFU << (32U - prefix));
}

}  // namespace

bool parse(std::string_view text, CidrBlock& result, std::string& error) {
    const auto slash = text.find('/');
    if (slash == std::string_view::npos || text.find('/', slash + 1) != std::string_view::npos) {
        error = "expected IPv4/prefix notation, for example 192.0.2.10/24";
        return false;
    }

    std::uint32_t address = 0;
    if (!parse_ipv4(text.substr(0, slash), address)) {
        error = "invalid IPv4 address";
        return false;
    }

    const auto prefix_text = text.substr(slash + 1);
    unsigned prefix = 0;
    const auto parsed = std::from_chars(prefix_text.data(), prefix_text.data() + prefix_text.size(), prefix);
    if (prefix_text.empty() || parsed.ec != std::errc{} ||
        parsed.ptr != prefix_text.data() + prefix_text.size() || prefix > 32) {
        error = "prefix must be an integer from 0 through 32";
        return false;
    }

    result = CidrBlock{address, prefix};
    error.clear();
    return true;
}

std::uint32_t network_address(const CidrBlock& block) noexcept {
    return block.address & mask_for(block.prefix);
}

std::uint32_t broadcast_address(const CidrBlock& block) noexcept {
    return network_address(block) | ~mask_for(block.prefix);
}

bool contains(const CidrBlock& block, std::string_view ipv4) noexcept {
    std::uint32_t candidate = 0;
    if (!parse_ipv4(ipv4, candidate)) return false;
    return (candidate & mask_for(block.prefix)) == network_address(block);
}

std::uint64_t usable_hosts(const CidrBlock& block) noexcept {
    if (block.prefix == 32) return 1;
    if (block.prefix == 31) return 2;
    return (std::uint64_t{1} << (32U - block.prefix)) - 2U;
}

std::string format_ipv4(std::uint32_t address) {
    return std::to_string((address >> 24U) & 255U) + "." +
           std::to_string((address >> 16U) & 255U) + "." +
           std::to_string((address >> 8U) & 255U) + "." +
           std::to_string(address & 255U);
}

}  // namespace cidrcalc
