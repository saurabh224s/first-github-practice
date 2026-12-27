#include "codec/qn_scale.hpp"
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <span>
#include <stdexcept>
namespace { int checks=0; void check(bool ok,const char* msg){++checks;if(!ok)throw std::runtime_error(msg);} bool near(long double a,long double b){return std::fabs(a-b)<1e-9L;} }
int main(){using codec::estimate_run_magnitude_qn_scale;try{
constexpr std::array sample{1,2,-2,-4,3,6,9,-1,-3};const auto p=estimate_run_magnitude_qn_scale(sample);
check(p.observation_count==9,"count");check(p.runs.size()==4,"runs");check(near(p.runs[0].mean_absolute_magnitude,1.5L),"run0");check(near(p.runs[1].mean_absolute_magnitude,3),"run1");check(near(p.runs[2].mean_absolute_magnitude,6),"run2");check(near(p.runs[3].mean_absolute_magnitude,2),"run3");
check(p.pairwise_distance_count==6,"pair count");check(p.order_statistic_rank==3,"rank");check(near(p.raw_qn,1.5L),"raw Qn");check(near(p.robust_scale,3.33285L),"scaled Qn");
constexpr std::array two{1,-3};const auto t=estimate_run_magnitude_qn_scale(two);check(t.runs.size()==2&&near(t.raw_qn,2),"two runs");
constexpr std::array equal{4,-4,4,-4};const auto e=estimate_run_magnitude_qn_scale(equal);check(near(e.raw_qn,0)&&near(e.robust_scale,0),"zero dispersion");
constexpr std::array one{7};const auto s=estimate_run_magnitude_qn_scale(one);check(s.runs.size()==1&&s.pairwise_distance_count==0&&near(s.robust_scale,0),"single");
const auto empty=estimate_run_magnitude_qn_scale(std::span<const int>{});check(empty.observation_count==0&&empty.runs.empty(),"empty");
constexpr std::array extremes{std::numeric_limits<int>::min(),0,std::numeric_limits<int>::max()};const auto x=estimate_run_magnitude_qn_scale(extremes);check(x.runs.size()==3,"extreme runs");check(x.runs[0].mean_absolute_magnitude==2147483648.0L,"INT_MIN");check(x.pairwise_distance_count==3,"extreme pairs");
constexpr std::array zeros{0,0,0};const auto z=estimate_run_magnitude_qn_scale(zeros);check(z.runs.size()==1&&z.order_statistic_rank==0,"zero run");
std::cout<<checks<<" checks passed\n";return 0;}catch(const std::exception&e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}}
