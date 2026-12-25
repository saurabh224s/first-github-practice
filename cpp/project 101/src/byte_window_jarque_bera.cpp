#include "codec/byte_window_jarque_bera.hpp"

#include "codec/byte_window_kurtosis.hpp"
#include "codec/byte_window_skewness.hpp"

#include <cmath>

namespace codec {

std::optional<ByteWindowJarqueBera> byte_jarque_bera_in_window(
    const BytePositionIndex& index, const std::size_t begin,
    const std::size_t end) {
    const auto skew = byte_skewness_in_window(index, begin, end);
    const auto kurt = byte_kurtosis_in_window(index, begin, end);
    if (!skew || !kurt || !skew->standardized_skewness ||
        !kurt->standardized_excess_kurtosis) {
        return std::nullopt;
    }

    const long double s = *skew->standardized_skewness;
    const long double k = *kurt->standardized_excess_kurtosis;
    const long double n = static_cast<long double>(skew->count);
    const long double jb = (n / 6.0L) * (s * s + (k * k) / 4.0L);
    const long double p = std::exp(-jb / 2.0L);

    return ByteWindowJarqueBera{
        skew->count,
        static_cast<double>(s),
        static_cast<double>(k),
        static_cast<double>(jb),
        static_cast<double>(p)};
}

}  // namespace codec
