#pragma once

#include "codec/byte_position_select.hpp"

#include <cstddef>
#include <optional>

namespace codec {

struct ByteWindowJarqueBera {
    std::size_t count{};
    double skewness{};
    double excess_kurtosis{};
    double statistic{};
    // Asymptotic chi-square(df=2) upper-tail probability: exp(-JB/2).
    double asymptotic_p_value{};
};

// Computes the Jarque-Bera normality diagnostic for unsigned bytes in
// the half-open window [begin, end). Returns nullopt for empty/reversed
// windows and constant windows (their standardized moments are undefined).
[[nodiscard]] std::optional<ByteWindowJarqueBera>
byte_jarque_bera_in_window(const BytePositionIndex& index,
                           std::size_t begin, std::size_t end);

}  // namespace codec
