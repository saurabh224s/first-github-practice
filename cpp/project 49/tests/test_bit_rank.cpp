#include "bitrank/bit_rank.hpp"
#include <cstdint>
#include <iostream>
int main() {
    int failures=0;
    auto check=[&](bool ok,const char* name){ if(!ok){std::cerr<<"FAIL "<<name<<'\n';++failures;} };
    check(bitrank::rank_inclusive(0,0)==0,"rank zero");
    check(bitrank::rank_inclusive(0b110101,3)==2,"rank inclusive");
    check(bitrank::rank_inclusive(~std::uint64_t{0},63)==64,"rank full width");
    check(!bitrank::rank_inclusive(1,64),"rank invalid position");
    check(bitrank::select(0b1011000,0)==3,"select first");
    check(bitrank::select(0b1011000,1)==4,"select second");
    check(bitrank::select(0b1011000,2)==6,"select third");
    check(!bitrank::select(0b1011000,3),"select missing");
    check(bitrank::select(std::uint64_t{1}<<63,0)==63,"select high bit");
    check(!bitrank::select(0,0),"select zero");
    if(failures==0) std::cout<<"10 checks passed\n";
    return failures==0?0:1;
}
