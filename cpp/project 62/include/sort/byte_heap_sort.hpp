#pragma once

#include <cstdint>
#include <vector>

namespace byte_heap_sort {

enum class Order { ascending, descending };

// Sorts values in place using heap sort. Runs in O(n log n) time
// and uses O(1) auxiliary storage.
void sort(std::vector<std::uint8_t>& values, Order order = Order::ascending);

} // namespace byte_heap_sort
