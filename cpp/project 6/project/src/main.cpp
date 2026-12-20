#include "jsonscope/json.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
int main(int argc,char** argv){
 if(argc!=2){std::cerr<<"Usage: jsonscope <file.json>\\n";return 2;}
 std::ifstream file(argv[1],std::ios::binary);if(!file){std::cerr<<"Error: cannot open '"<<argv[1]<<"'\\n";return 2;}
 std::string input((std::istreambuf_iterator<char>(file)),{});auto result=jsonscope::validate(input);
 if(result.valid){std::cout<<"Valid JSON ("<<input.size()<<" bytes)\\n";return 0;}
 std::cerr<<"Invalid JSON at byte "<<result.error_offset<<": "<<result.message<<"\\n";return 1;
}
