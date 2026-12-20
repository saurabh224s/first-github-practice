#include "hashtrail.hpp"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <stdexcept>
int main(int argc,char** argv){
 if(argc<3){std::cerr<<"Usage:\n  hashtrail hash <file>\n  hashtrail verify <file> <sha256-hex>\n";return 2;}
 try{std::string command=argv[1];auto digest=hashtrail::to_hex(hashtrail::sha256_file(argv[2]));
  if(command=="hash"&&argc==3){std::cout<<digest<<"  "<<argv[2]<<'\n';return 0;}
  if(command=="verify"&&argc==4){std::string expected=argv[3];if(!hashtrail::is_hex_digest(expected)){std::cerr<<"Expected digest must contain exactly 64 hexadecimal characters.\n";return 2;}std::transform(expected.begin(),expected.end(),expected.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});if(digest==expected){std::cout<<"OK "<<argv[2]<<'\n';return 0;}std::cout<<"MISMATCH "<<argv[2]<<'\n';return 1;}
  std::cerr<<"Invalid command or arguments.\n";return 2;
 }catch(const std::exception& e){std::cerr<<"hashtrail: "<<e.what()<<'\n';return 2;}
}
