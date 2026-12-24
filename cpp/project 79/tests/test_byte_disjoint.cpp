#include "codec/byte_disjoint.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>
namespace {
int checks = 0;
#define CHECK(condition) do { ++checks; if (!(condition)) { \
 std::cerr << "FAIL line " << __LINE__ << ": " #condition << '\n'; return 1; } } while (false)
template<class F> bool throws_invalid_argument(F&& f) {
 try { f(); } catch (const std::invalid_argument&) { return true; }
 return false;
}
}
int main() {
 using Bytes = std::vector<std::uint8_t>;
 using byte_disjoint::are_disjoint_sorted;
 CHECK(are_disjoint_sorted({}, {}));
 CHECK(are_disjoint_sorted({}, {1,2,3}));
 CHECK(are_disjoint_sorted({1,2,3}, {}));
 CHECK(are_disjoint_sorted({1,3,5}, {2,4,6}));
 CHECK(are_disjoint_sorted({0,10}, {1,9,255}));
 CHECK(!are_disjoint_sorted({1,2,3}, {3,4,5}));
 CHECK(!are_disjoint_sorted({7}, {7}));
 CHECK(!are_disjoint_sorted({2,2,2}, {2}));
 CHECK(are_disjoint_sorted({2,2,4}, {1,3,5}));
 CHECK(!are_disjoint_sorted({0,255}, {255}));
 CHECK(are_disjoint_sorted({0}, {255}));
 CHECK(throws_invalid_argument([] { (void)are_disjoint_sorted({2,1}, {3,4}); }));
 CHECK(throws_invalid_argument([] { (void)are_disjoint_sorted({1,2}, {4,3}); }));
 const Bytes left{1,2,4}, right{3,5,7};
 (void)are_disjoint_sorted(left,right);
 CHECK(left == Bytes({1,2,4}));
 CHECK(right == Bytes({3,5,7}));
 std::cout << checks << " checks passed\n";
}
