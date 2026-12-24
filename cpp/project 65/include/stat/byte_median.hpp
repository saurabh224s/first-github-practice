#pragma once
#include <cstdint>
#include <optional>
#include <vector>
namespace byte_median {
[[nodiscard]] std::optional<double> median(const std::vector<std::uint8_t>& values);
}
