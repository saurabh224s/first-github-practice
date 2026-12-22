#pragma once

#include <cstdint>
#include <span>

namespace crc32kit {
// Compute the standard CRC-32/ISO-HDLC checksum (polynomial 0xEDB88320).
[[nodiscard]] std::uint32_t compute(std::span<const std::uint8_t> bytes) noexcept;
}
