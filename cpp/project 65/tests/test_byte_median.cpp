#include "stat/byte_median.hpp"
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>
namespace { int checks=0, failures=0; void check(bool ok,const char* label){++checks;if(!ok){++failures;std::cerr<<"FAIL: "<<label<<'\n';}} bool near(std::optional<double> v,double e){return v && std::abs(*v-e)<1e-9;} }
int main(){
 check(near(byte_median::median({1,3,2}),2.0),"odd count");
 check(near(byte_median::median({1,2,3,4}),2.5),"even count average");
 check(near(byte_median::median({9,9,1,1}),5.0),"even duplicates");
 check(near(byte_median::median({7}),7.0),"single value");
 check(!byte_median::median({}),"empty input");
 check(near(byte_median::median({0,255}),127.5),"byte extremes");
 check(near(byte_median::median({255,0,255}),255.0),"maximum byte");
 check(near(byte_median::median({8,2,4,6}),5.0),"unordered input");
 const std::vector<std::uint8_t> input{8,2,4,6}; const auto original=input;
 (void)byte_median::median(input);
 check(input==original,"input remains unchanged");
 check(near(byte_median::median({5,5,5,5,5}),5.0),"all equal");
 if(failures){std::cerr<<failures<<" of "<<checks<<" checks failed\n";return 1;}
 std::cout<<checks<<" checks passed\n";
}
