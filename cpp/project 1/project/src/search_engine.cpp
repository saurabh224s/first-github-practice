#include "pulsesearch/search_engine.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iterator>
#include <utility>
namespace pulsesearch {
namespace { constexpr double k1=1.2, b=0.75; constexpr std::size_t preview_size=180; }
std::vector<std::string> SearchEngine::tokenize(const std::string& text) {
 std::vector<std::string> out; std::string token;
 for(unsigned char c:text) { if(std::isalnum(c)) token.push_back(static_cast<char>(std::tolower(c))); else if(!token.empty()){out.push_back(std::move(token));token.clear();} }
 if (!token.empty()) out.push_back(std::move(token));
 return out;
}
void SearchEngine::add_document(const std::filesystem::path& path,std::string content) {
 Document d; d.path=path; d.content=std::move(content); auto terms=tokenize(d.content); d.length=terms.size();
 for(const auto& t:terms) ++d.term_frequency[t];
 for(const auto& [t,n]:d.term_frequency){(void)n;++document_frequency_[t];}
 documents_.push_back(std::move(d));
}
std::size_t SearchEngine::index_directory(const std::filesystem::path& root) {
 documents_.clear(); document_frequency_.clear(); std::error_code ec;
 if(!std::filesystem::is_directory(root,ec)||ec) return 0;
 for(std::filesystem::recursive_directory_iterator it(root,std::filesystem::directory_options::skip_permission_denied,ec),end;it!=end;it.increment(ec)) {
  if(ec){ec.clear();continue;} if(!it->is_regular_file(ec)||ec){ec.clear();continue;}
  auto ext=it->path().extension().string(); if(ext!=".txt"&&ext!=".md") continue;
  std::ifstream in(it->path(),std::ios::binary); if(!in) continue;
  std::string body((std::istreambuf_iterator<char>(in)),{}); add_document(it->path(),std::move(body));
 }
 return documents_.size();
}
std::vector<SearchResult> SearchEngine::search(const std::string& query,std::size_t limit) const {
 auto terms=tokenize(query); std::vector<SearchResult> out; if(terms.empty()||documents_.empty()||limit==0)return out;
 double total=0; for(const auto& d:documents_) total+=static_cast<double>(d.length);
 const double avg=total/static_cast<double>(documents_.size());
 for(const auto& d:documents_) {
  double score=0;
  for(const auto& term:terms) { auto it=d.term_frequency.find(term); if(it==d.term_frequency.end())continue;
   const double tf=static_cast<double>(it->second), df=static_cast<double>(document_frequency_.at(term)), n=static_cast<double>(documents_.size());
   const double idf=std::log(1.0+(n-df+0.5)/(df+0.5));
   const double norm=avg>0?(1.0-b+b*static_cast<double>(d.length)/avg):1.0;
   score+=idf*(tf*(k1+1.0))/(tf+k1*norm);
  }
  if(score>0){auto preview=d.content.substr(0,preview_size);if(d.content.size()>preview_size)preview+="...";out.push_back({d.path,score,std::move(preview)});}
 }
 std::sort(out.begin(),out.end(),[](const auto& a,const auto& c){if(a.score!=c.score)return a.score>c.score;return a.path.generic_string()<c.path.generic_string();});
 if (out.size() > limit) out.resize(limit);
 return out;
}
std::size_t SearchEngine::document_count() const noexcept{return documents_.size();}
}