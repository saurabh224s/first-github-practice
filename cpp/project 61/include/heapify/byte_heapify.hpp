#pragma once
#include <cstddef>
#include <vector>
namespace heapify {
enum class Order { min, max };
void build_heap(std::vector<unsigned char>& values, Order order);
bool is_heap(const std::vector<unsigned char>& values, Order order) noexcept;
}
