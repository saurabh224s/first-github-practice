#include "codec/byte_window_error_outliers.hpp"
#include <array>
#include <cstdlib>
#include <iostream>
#include <span>
namespace { int checks=0; void expect(bool ok,const char* name){++checks;if(!ok){std::cerr<<"FAIL: "<<name<<'\n';std::exit(1);}} }
int main(){
 using codec::byte_window_error_outliers;
 constexpr std::array<std::uint8_t,8> a{20,20,20,20,20,20,20,20};
 constexpr std::array<std::uint8_t,8> p{20,21,19,20,22,20,20,50};
 const auto r=byte_window_error_outliers(a,p);
 expect(r.has_value(),"valid paired input");
 expect(r->count==8,"observation count");
 expect(r->residuals.size()==8,"residual count");
 expect(r->q1==0,"first quartile");
 expect(r->q3==1,"third quartile nearest rank");
 expect(r->interquartile_range==1,"IQR");
 expect(r->lower_fence==-1.5,"lower Tukey fence");
 expect(r->upper_fence==2.5,"upper Tukey fence");
 expect(r->outlier_count()==1,"one outlier");
 expect(r->outlier_indices[0]==7,"outlier original index");
 expect(r->residuals[7]==30,"outlier residual");
 constexpr std::array<std::uint8_t,4> same{9,9,9,9};
 const auto clean=byte_window_error_outliers(same,same);
 expect(clean.has_value(),"identical inputs valid");
 expect(clean->outlier_count()==0,"zero residuals are not outliers");
 expect(clean->q1==0 && clean->q3==0,"zero IQR");
 constexpr std::array<std::uint8_t,10> no_outlier_a{10,10,10,10,10,10,10,10,10,10};
 constexpr std::array<std::uint8_t,10> no_outlier_p{8,9,10,10,11,11,12,12,13,13};
 const auto ordinary=byte_window_error_outliers(no_outlier_a,no_outlier_p);
 expect(ordinary->outlier_count()==0,"ordinary spread has no outlier");
 constexpr std::array<std::uint8_t,2> low{0,255}, high{255,0};
 const auto extremes=byte_window_error_outliers(low,high);
 expect(extremes->residuals[0]==255 && extremes->residuals[1]==-255,"signed byte extremes");
 expect(!byte_window_error_outliers(std::span<const std::uint8_t>{},std::span<const std::uint8_t>{}),"empty input rejected");
 constexpr std::array<std::uint8_t,1> one{1};
 expect(!byte_window_error_outliers(one,same),"unequal lengths rejected");
 std::cout<<checks<<" checks passed\n";
}
