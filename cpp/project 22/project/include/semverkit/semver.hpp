#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
namespace semverkit {
struct Version {
    std::uint64_t major{}, minor{}, patch{};
    std::vector<std::string> prerelease;
    std::string build;
};
[[nodiscard]] std::optional<Version> parse(std::string_view text);
[[nodiscard]] int compare(const Version& left, const Version& right) noexcept;
} // namespace semverkit
