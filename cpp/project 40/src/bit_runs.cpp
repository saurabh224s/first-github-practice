#include "bitrun/bit_runs.hpp"
namespace bitrun {
RunStats analyze(const std::uint64_t value) noexcept {
  RunStats result{};
  unsigned current_length = 0;
  bool previous = false;
  bool has_previous = false;
  for (unsigned position = 0; position < 64; ++position) {
    const bool set = ((value >> position) & 1U) != 0;
    if (!has_previous || set != previous) {
      current_length = 1;
      if (set) ++result.one_runs;
      else ++result.zero_runs;
    } else {
      ++current_length;
    }
    if (set && current_length > result.longest_ones)
      result.longest_ones = current_length;
    if (!set && current_length > result.longest_zeros)
      result.longest_zeros = current_length;
    previous = set;
    has_previous = true;
  }
  return result;
}
}  // namespace bitrun
