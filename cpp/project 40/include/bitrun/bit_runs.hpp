#pragma once
#include <cstdint>
namespace bitrun {
struct RunStats {
  unsigned longest_ones{};
  unsigned longest_zeros{};
  unsigned one_runs{};
  unsigned zero_runs{};
};
RunStats analyze(std::uint64_t value) noexcept;
}  // namespace bitrun
