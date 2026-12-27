#include "codec/byte_window_error_run_magnitude_mad_scale.hpp"
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <span>
#include <stdexcept>
namespace { int checks=0; void check(bool ok,const char* what){++checks;if(!ok)throw std::runtime_error(what);} bool near(long double a,long double b){return std::fabs(a-b)<=1e-9L;} }
int main(){ using codec::estimate_run_magnitude_mad_scale; try {
 constexpr std::array sample{1,2,-2,-4,3,6,9,-1,-3}; const auto p=estimate_run_magnitude_mad_scale(sample);
 check(p.observation_count==9,"count"); check(p.runs.size()==4,"runs");
 check(p.runs[0].start_index==0&&p.runs[0].length==2,"boundary");
 check(near(p.runs[0].mean_absolute_magnitude,1.5L),"run mean 0");
 check(near(p.runs[1].mean_absolute_magnitude,3.0L),"run mean 1");
 check(near(p.runs[2].mean_absolute_magnitude,6.0L),"run mean 2");
 check(near(p.runs[3].mean_absolute_magnitude,2.0L),"run mean 3");
 check(near(p.median_magnitude,2.5L),"median"); check(near(p.median_absolute_deviation,0.75L),"MAD");
 check(near(p.normal_consistent_scale,1.1119516638792015L),"scaled MAD");
 constexpr std::array equal{4,-4,4,-4}; const auto e=estimate_run_magnitude_mad_scale(equal);
 check(near(e.median_absolute_deviation,0),"zero MAD"); check(near(e.normal_consistent_scale,0),"zero scale");
 constexpr std::array zeros{0,0,0}; const auto z=estimate_run_magnitude_mad_scale(zeros);
 check(z.runs.size()==1&&z.runs[0].length==3,"zero run"); check(near(z.median_magnitude,0),"zero median");
 const auto empty=estimate_run_magnitude_mad_scale(std::span<const int>{});
 check(empty.observation_count==0&&empty.runs.empty(),"empty");
 constexpr std::array one{7}; const auto s=estimate_run_magnitude_mad_scale(one);
 check(s.runs.size()==1&&near(s.median_magnitude,7),"single");
 constexpr std::array extremes{std::numeric_limits<int>::min(),0,std::numeric_limits<int>::max()};
 const auto x=estimate_run_magnitude_mad_scale(extremes); check(x.runs.size()==3,"extreme count");
 check(x.runs[0].mean_absolute_magnitude==2147483648.0L,"INT_MIN");
 check(x.runs[2].mean_absolute_magnitude==2147483647.0L,"INT_MAX");
 check(near(x.median_magnitude,2147483647.0L),"extreme median");
 constexpr std::array alternating{1,-1,1,-1,1}; const auto a=estimate_run_magnitude_mad_scale(alternating);
 check(a.runs.size()==5&&near(a.median_absolute_deviation,0),"alternating");
 constexpr std::array mixed{1,0,0,-2}; const auto m=estimate_run_magnitude_mad_scale(mixed);
 check(m.runs.size()==3&&m.runs[1].start_index==1,"zero boundary"); check(near(m.median_magnitude,1),"mixed median");
 std::cout<<checks<<" checks passed\n"; return 0;
 }catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;} }
