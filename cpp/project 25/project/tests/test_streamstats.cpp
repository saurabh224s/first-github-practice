#include "streamstats.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {
int failures = 0;
void check(bool condition, const std::string& name) {
    if (!condition) { std::cerr << "FAIL: " << name << '\n'; ++failures; }
}
bool close(double a, double b) { return std::abs(a - b) < 1e-10; }
}

int main() {
    streamstats::Statistics empty;
    check(empty.count() == 0, "empty count");
    check(empty.mean() == 0.0, "empty mean sentinel");
    check(!empty.sample_variance().has_value(), "empty sample variance unavailable");

    streamstats::Statistics one;
    one.add(7.5);
    check(one.count() == 1, "single count");
    check(close(one.mean(), 7.5), "single mean");
    check(close(one.population_variance(), 0.0), "single population variance");
    check(!one.sample_variance().has_value(), "single sample variance unavailable");

    streamstats::Statistics values;
    values.add(2.0); values.add(4.0); values.add(4.0); values.add(4.0);
    values.add(5.0); values.add(5.0); values.add(7.0); values.add(9.0);
    check(values.count() == 8, "count eight");
    check(close(values.mean(), 5.0), "mean five");
    check(close(values.minimum(), 2.0), "minimum");
    check(close(values.maximum(), 9.0), "maximum");
    check(close(values.population_variance(), 4.0), "population variance");
    check(close(*values.sample_variance(), 32.0 / 7.0), "sample variance");

    streamstats::Statistics negatives;
    negatives.add(-3.0); negatives.add(-1.0);
    check(close(negatives.mean(), -2.0), "negative mean");
    check(close(negatives.minimum(), -3.0), "negative minimum");
    check(close(negatives.maximum(), -1.0), "negative maximum");

    bool rejected = false;
    try { values.add(std::numeric_limits<double>::infinity()); }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected, "infinity rejected");
    rejected = false;
    try { values.add(std::numeric_limits<double>::quiet_NaN()); }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected, "NaN rejected");

    if (failures == 0) std::cout << "All StreamStats tests passed\n";
    return failures == 0 ? 0 : 1;
}
