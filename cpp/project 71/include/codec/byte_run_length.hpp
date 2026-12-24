#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace byte_run_length {

struct Run {
    std::uint8_t value{};
    std::size_t length{};

    friend bool operator==(const Run&, const Run&) = default;
};

[[nodiscard]] std::vector<Run> encode(const std::vector<std::uint8_t>& bytes);
[[nodiscard]] std::vector<std::uint8_t> decode(const std::vector<Run>& runs);

} // namespace byte_run_length
