#include "base64kit/base64.hpp"
#include <iostream>
#include <string>
int main() {
  int failures=0; auto check=[&](bool ok,const char* name){if(!ok){std::cerr<<"FAIL: "<<name<<'\n';++failures;}};
  check(base64kit::encode("")=="", "empty encode");
  check(base64kit::encode("f")=="Zg==", "RFC vector f");
  check(base64kit::encode("fo")=="Zm8=", "RFC vector fo");
  check(base64kit::encode("foo")=="Zm9v", "RFC vector foo");
  check(base64kit::encode("foobar")=="Zm9vYmFy", "RFC vector foobar");
  for (const std::string& value : {std::string(""),std::string("a"),std::string("ab"),std::string("abc"),std::string("binary\0\xff",8)}) {std::string decoded,error; check(base64kit::decode(base64kit::encode(value),decoded,error)&&decoded==value,"binary round trip");}
  for (const std::string bad : {"A", "A===", "Zg=", "Zh==", "Zm9=", "Zm$=" , "Zm9v===="}) {std::string decoded,error; check(!base64kit::decode(bad,decoded,error),"reject malformed input");}
  std::string decoded,error; check(base64kit::decode("Zg==",decoded,error)&&decoded=="f","decode RFC vector");
  decoded = "stale"; error.clear();
  check(!base64kit::decode("Zm9v====",decoded,error) && decoded.empty() && !error.empty(),"clear output after malformed block");
  check(!base64kit::decode("Zm==AAAA",decoded,error),"reject padding before final block");
  if (failures) return 1;
  std::cout << "All Base64Kit checks passed\n";
  return 0;
}
