#include "codec/byte_window_error_quantiles.hpp"
#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <span>
namespace { int checks=0; void expect(bool v,const char* n){++checks;if(!v){std::cerr<<"FAIL: "<<n<<'\n';std::exit(1);}} }
int main(){
 using codec::byte_window_error_quantiles;
 constexpr std::array<std::uint8_t,5>a{10,20,30,40,50},p{12,18,33,39,53};
 const auto h=byte_window_error_quantiles(a,p);
 expect(h.has_value(),"valid inputs"); expect(h->count==5,"count");
 expect(h->quantile(0.2)==-2,"q20 nearest rank"); expect(h->median()==2,"median q50");
 expect(h->quantile(0.8)==3,"q80"); expect(h->quantile(1.0)==3,"maximum q100");
 expect(!h->quantile(0.0),"zero probability rejected"); expect(!h->quantile(-0.1),"negative probability rejected");
 expect(!h->quantile(1.1),"probability above one rejected"); expect(!h->quantile(std::numeric_limits<double>::quiet_NaN()),"NaN rejected");
 expect(!h->quantile(std::numeric_limits<double>::infinity()),"infinity rejected");
 constexpr std::array<std::uint8_t,4>same{7,7,7,7};
 const auto exact=byte_window_error_quantiles(same,same);
 expect(exact->median()==0,"zero residual median"); expect(exact->quantile(1.0)==0,"constant residual max");
 constexpr std::array<std::uint8_t,2>lo{0,255},hi{255,0};
 const auto extremes=byte_window_error_quantiles(lo,hi);
 expect(extremes->quantile(0.5)==-255,"minimum signed residual"); expect(extremes->quantile(1.0)==255,"maximum signed residual");
 expect(!byte_window_error_quantiles(std::span<const std::uint8_t>{},std::span<const std::uint8_t>{}),"empty rejected");
 constexpr std::array<std::uint8_t,1>one{1}; expect(!byte_window_error_quantiles(one,same),"length mismatch rejected");
 std::size_t total=0; for(auto n:h->frequencies) total+=n; expect(total==h->count,"histogram count invariant");
 expect(h->quantile(0.4)==-1,"q40"); expect(h->quantile(0.6)==2,"q60");
 std::cout<<checks<<" checks passed\n";
}
