#include "streamstats.hpp"

#include <cmath>
#include <stdexcept>

namespace streamstats {

void Statistics::add(double value) {
    if (!std::isfinite(value)) {
        throw std::invalid_argument("value must be finite");
    }
    if (count_ == 0) {
        count_ = 1;
        mean_ = value;
        m2_ = 0.0;
        minimum_ = value;
        maximum_ = value;
        return;
    }
    if (count_ == static_cast<std::size_t>(-1)) {
        throw std::overflow_error("sample count overflow");
    }

    const std::size_t next_count = count_ + 1;
    const double delta = value - mean_;
    const double next_mean = mean_ + delta / static_cast<double>(next_count);
    const double delta_after = value - next_mean;
    const double next_m2 = m2_ + delta * delta_after;
    if (!std::isfinite(next_mean) || !std::isfinite(next_m2)) {
        throw std::overflow_error("statistics overflow");
    }

    count_ = next_count;
    mean_ = next_mean;
    m2_ = next_m2;
    if (value < minimum_) minimum_ = value;
    if (value > maximum_) maximum_ = value;
}

std::size_t Statistics::count() const noexcept { return count_; }
double Statistics::mean() const noexcept { return mean_; }
double Statistics::population_variance() const noexcept {
    return count_ == 0 ? 0.0 : m2_ / static_cast<double>(count_);
}
std::optional<double> Statistics::sample_variance() const noexcept {
    if (count_ < 2) return std::nullopt;
    return m2_ / static_cast<double>(count_ - 1);
}
double Statistics::minimum() const noexcept { return minimum_; }
double Statistics::maximum() const noexcept { return maximum_; }

} // namespace streamstats
