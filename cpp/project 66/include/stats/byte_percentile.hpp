#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace bytepercentile {
// Nearest-rank percentile: p is in [1,100], rank = ceil(p*n/100), one-based.
std::optional<std::uint8_t> percentile(const std::vector<std::uint8_t>& values,
                                      unsigned p);
}
