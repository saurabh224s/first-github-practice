#include "codec/byte_window_error_run_magnitude_quantiles.hpp"
#include <climits>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>
namespace {
int checks=0;
void require(bool ok,const char* label){++checks;if(!ok){std::cerr<<"FAIL: "<<label<<'\n';std::exit(1);}}
bool close(long double a,long double b){return std::fabs(a-b)<1e-12L;}
}
int main(){
 using codec::analyze_error_run_magnitude_quantiles;
 const std::vector<int> sample{1,2,-2,-4,3,6,9,-1,-3};
 const auto p=analyze_error_run_magnitude_quantiles(sample);
 require(p.observation_count==9,"observation count"); require(p.run_count==4,"run count");
 require(p.sorted_run_mean_magnitudes.size()==4,"sorted size");
 require(close(p.sorted_run_mean_magnitudes[0],1.5L),"sorted first");
 require(close(p.sorted_run_mean_magnitudes[1],2.0L),"sorted second");
 require(close(p.sorted_run_mean_magnitudes[2],3.0L),"sorted third");
 require(close(p.sorted_run_mean_magnitudes[3],6.0L),"sorted fourth");
 require(close(p.minimum,1.5L),"minimum"); require(close(p.median,2.5L),"even median");
 require(close(p.percentile_90,6.0L),"p90"); require(close(p.percentile_95,6.0L),"p95");
 require(close(p.maximum,6.0L),"maximum");
 const std::vector<int> empty; const auto e=analyze_error_run_magnitude_quantiles(empty);
 require(e.observation_count==0&&e.run_count==0,"empty counts");
 require(e.sorted_run_mean_magnitudes.empty(),"empty distribution");
 require(close(e.median,0)&&close(e.percentile_90,0),"empty statistics");
 const std::vector<int> one{4,8,12}; const auto o=analyze_error_run_magnitude_quantiles(one);
 require(o.run_count==1,"single run"); require(close(o.median,8),"single median");
 require(close(o.percentile_95,8),"single percentile");
 const std::vector<int> zeros{0,0,0}; const auto z=analyze_error_run_magnitude_quantiles(zeros);
 require(z.run_count==1&&close(z.maximum,0),"zero run");
 const std::vector<int> alt{1,-2,3,-4,5}; const auto a=analyze_error_run_magnitude_quantiles(alt);
 require(a.run_count==5,"alternating runs"); require(close(a.median,3),"odd median");
 const std::vector<int> extremes{INT_MIN,INT_MAX}; const auto x=analyze_error_run_magnitude_quantiles(extremes);
 require(x.run_count==2,"extreme count"); require(x.maximum>static_cast<long double>(INT_MAX),"INT_MIN safe");
 std::cout<<checks<<" checks passed\n";
}
