#pragma once

#include <cstddef>
#include <optional>

namespace streamstats {

class Statistics {
public:
    void add(double value);
    [[nodiscard]] std::size_t count() const noexcept;
    [[nodiscard]] double mean() const noexcept;
    [[nodiscard]] double population_variance() const noexcept;
    [[nodiscard]] std::optional<double> sample_variance() const noexcept;
    [[nodiscard]] double minimum() const noexcept;
    [[nodiscard]] double maximum() const noexcept;

private:
    std::size_t count_{0};
    double mean_{0.0};
    double m2_{0.0};
    double minimum_{0.0};
    double maximum_{0.0};
};

} // namespace streamstats
