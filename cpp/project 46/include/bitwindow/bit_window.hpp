#pragma once

#include <cstdint>
#include <optional>

namespace bitwindow {

// Return a mask containing the lowest width bits. Width must be in [1, 64].
[[nodiscard]] std::optional<std::uint64_t> low_mask(unsigned width) noexcept;

// Return width consecutive one-bits beginning at bit first.
// Valid ranges satisfy first < 64, width > 0, and width <= 64 - first.
[[nodiscard]] std::optional<std::uint64_t> range_mask(unsigned first,
                                                      unsigned width) noexcept;

}  // namespace bitwindow
