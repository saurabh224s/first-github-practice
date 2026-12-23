#include "bitsetops/bit_set.hpp"
#include <iostream>
int main() {
 bitsetops::BitSet a(10), b(10);
 for(auto i:{1U,3U,5U,8U}) a.set(i);
 for(auto i:{3U,4U,8U,9U}) b.set(i);
 const auto u=a.unite(b), in=a.intersect(b), d=a.difference(b);
 std::cout<<"union="<<u.count()<<" intersection="<<in.count()<<" difference="<<d.count()<<"\n";
}
