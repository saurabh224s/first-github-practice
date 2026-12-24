#include "heapify/byte_heapify.hpp"
#include <algorithm>
namespace heapify {
namespace {
bool before(unsigned char a, unsigned char b, Order order) noexcept {
    return order == Order::min ? a < b : a > b;
}
void sift_down(std::vector<unsigned char>& v, std::size_t root, std::size_t count, Order order) {
    while (root < count / 2) {
        std::size_t child = root * 2 + 1;
        if (child + 1 < count && before(v[child + 1], v[child], order)) ++child;
        if (!before(v[child], v[root], order)) break;
        std::swap(v[root], v[child]);
        root = child;
    }
}
}
void build_heap(std::vector<unsigned char>& values, Order order) {
    for (std::size_t i = values.size() / 2; i > 0; --i)
        sift_down(values, i - 1, values.size(), order);
}
bool is_heap(const std::vector<unsigned char>& values, Order order) noexcept {
    for (std::size_t child = 1; child < values.size(); ++child) {
        const std::size_t parent = (child - 1) / 2;
        if (before(values[child], values[parent], order)) return false;
    }
    return true;
}
}
