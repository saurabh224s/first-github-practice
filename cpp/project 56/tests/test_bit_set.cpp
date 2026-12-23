#include "bitsetops/bit_set.hpp"
#include <iostream>
#include <stdexcept>
#define CHECK(x) do { if(!(x)) { std::cerr<<"FAIL line "<<__LINE__<<": " #x "\n"; return 1; } } while(false)
int main() {
 using bitsetops::BitSet;
 BitSet a(130), b(130);
 a.set(0); a.set(64); a.set(129);
 b.set(64); b.set(65);
 const auto u=a.unite(b), in=a.intersect(b), d=a.difference(b);
 CHECK(u.count()==4); CHECK(in.count()==1); CHECK(in.test(64));
 CHECK(d.count()==2); CHECK(d.test(0)); CHECK(d.test(129));
 CHECK(!d.test(64)); CHECK(a.count()==3); CHECK(b.count()==2);
 BitSet empty(0); CHECK(empty.count()==0);
 bool threw=false; try { a.set(130); } catch(const std::out_of_range&) { threw=true; } CHECK(threw);
 threw=false; try { (void)a.unite(BitSet(129)); } catch(const std::invalid_argument&) { threw=true; } CHECK(threw);
 BitSet edge(65); edge.set(64); CHECK(edge.unite(BitSet(65)).count()==1);
 std::cout<<"13 checks passed\n";
}
