#include "pulsesearch/search_engine.hpp"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
int main(){
 namespace fs=std::filesystem;auto root=fs::temp_directory_path()/"pulsesearch-test-corpus";fs::remove_all(root);fs::create_directories(root);
 {std::ofstream a(root/"cpp.txt");a<<"C++ systems programming uses memory management and fast algorithms.";std::ofstream b(root/"python.md");b<<"Python supports data science and machine learning.";std::ofstream c(root/"other.txt");c<<"Gardening soil plants flowers.";}
 pulsesearch::SearchEngine engine;assert(engine.index_directory(root)==3);assert(engine.document_count()==3);
 auto found=engine.search("memory management");assert(!found.empty());assert(found.front().path.filename()=="cpp.txt");
 assert(engine.search("  ").empty());assert(engine.search("absentword").empty());assert(engine.search("memory",0).empty());
 fs::remove_all(root);std::cout<<"All PulseSearch tests passed.\n";
}