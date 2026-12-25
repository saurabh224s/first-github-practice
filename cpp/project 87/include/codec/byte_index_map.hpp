#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace byte_index_map {

struct ByteStats {
    std::optional<std::size_t> first_index;
    std::optional<std::size_t> last_index;
    std::size_t frequency{0};

    friend bool operator==(const ByteStats&, const ByteStats&) = default;
};

using Index = std::array<ByteStats, 256>;

// Builds first/last position and frequency metadata for every possible byte.
[[nodiscard]] Index build(std::span<const std::uint8_t> values) noexcept;

} // namespace byte_index_map
