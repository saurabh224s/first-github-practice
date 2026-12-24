#include "sort/byte_heap_sort.hpp"

#include <functional>
#include <algorithm>

namespace byte_heap_sort {

void sort(std::vector<std::uint8_t>& values, Order order) {
    if (order == Order::ascending) {
        std::make_heap(values.begin(), values.end(), std::less<>{});
        std::sort_heap(values.begin(), values.end(), std::less<>{});
    } else {
        std::make_heap(values.begin(), values.end(), std::greater<>{});
        std::sort_heap(values.begin(), values.end(), std::greater<>{});
    }
}

} // namespace byte_heap_sort
