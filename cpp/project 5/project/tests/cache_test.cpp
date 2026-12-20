#include "cache.hpp"
#include <chrono>
#include <iostream>
#include <stdexcept>
namespace {
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
}
int main() {
    using namespace std::chrono_literals;
    auto now = cachecraft::Cache::TimePoint{};
    cachecraft::Cache cache(2, [&now] { return now; });
    require(cache.capacity() == 2, "capacity mismatch");
    require(cache.set("a", "one"), "first insert should report insertion");
    require(cache.set("b", "two"), "second insert should report insertion");
    require(cache.get("a") == "one", "get should return value");
    require(cache.set("c", "three"), "third insert should report insertion");
    require(!cache.get("b"), "least-recently-used key should be evicted");
    require(cache.get("a") == "one", "recent key should remain");
    require(!cache.set("a", "updated"), "existing key should report update");
    require(cache.get("a") == "updated", "updated value missing");
    require(cache.erase("c"), "erase should remove existing key");
    require(!cache.erase("c"), "second erase should report missing key");
    cache.set("temporary", "value", 5ms);
    now += 5ms;
    require(!cache.get("temporary"), "entry should expire at its deadline");
    cache.erase("a");
    cache.set("short", "value", 10ms);
    now += 10ms;
    require(cache.size() == 0, "size should purge expired entries");
    bool rejected = false;
    try { cachecraft::Cache invalid(0); } catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "zero capacity should be rejected");
    rejected = false;
    try { cache.set("", "value"); } catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "empty key should be rejected");
    rejected = false;
    try { cache.set("x", "value", 0ms); } catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "non-positive TTL should be rejected");
    std::cout << "All CacheCraft checks passed\n";
}
