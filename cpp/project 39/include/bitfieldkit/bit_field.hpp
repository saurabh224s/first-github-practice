#pragma once
#include <cstdint>
namespace bitfieldkit {
[[nodiscard]] bool extract(std::uint64_t value, unsigned offset, unsigned width,
                           std::uint64_t& result) noexcept;
[[nodiscard]] bool insert(std::uint64_t original, unsigned offset, unsigned width,
                          std::uint64_t field, std::uint64_t& result) noexcept;
}  // namespace bitfieldkit
