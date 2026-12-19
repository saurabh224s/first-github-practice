#include "pulsesearch/search_engine.hpp"
#include <cstdlib>
#include <iostream>
int main(int argc,char* argv[]) {
 if(argc<3){std::cout<<"PulseSearch — local document search\nUsage: "<<argv[0]<<" <folder> <search terms...>\n";return EXIT_FAILURE;}
 std::string query;for(int i=2;i<argc;++i){if(!query.empty())query+=' ';query+=argv[i];}
 pulsesearch::SearchEngine engine;auto count=engine.index_directory(argv[1]);
 if(count==0){std::cerr<<"No readable .txt or .md documents found in: "<<argv[1]<<'\n';return EXIT_FAILURE;}
 std::cout<<"Indexed "<<count<<" document(s). Results for: "<<query<<"\n\n";
 auto results=engine.search(query);if(results.empty()){std::cout<<"No matching documents.\n";return EXIT_SUCCESS;}
 for(std::size_t i=0;i<results.size();++i)std::cout<<i+1<<". "<<results[i].path.string()<<" [score: "<<results[i].score<<"]\n   "<<results[i].preview<<"\n\n";
 return EXIT_SUCCESS;
}