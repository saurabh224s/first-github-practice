#include "hashtrail.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
void require(bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);}
int main(){try{
 require(hashtrail::to_hex(hashtrail::sha256(""))=="e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855","empty vector");
 require(hashtrail::to_hex(hashtrail::sha256("abc"))=="ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad","abc vector");
 require(hashtrail::to_hex(hashtrail::sha256(std::string(1000,'a')))== "41edece42d63e8d9bf515a9ba6932e1c20cbc9f5a5d134645adb5db1b9737ea3","multi-block vector");
 require(hashtrail::is_hex_digest(std::string(64,'a')),"valid hex");require(!hashtrail::is_hex_digest("xyz"),"invalid hex");
 auto path=std::filesystem::temp_directory_path()/"hashtrail-test.bin";{std::ofstream f(path,std::ios::binary);f<<"abc";}
 require(hashtrail::to_hex(hashtrail::sha256_file(path))=="ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad","file hash");std::filesystem::remove(path);
 std::cout<<"All HashTrail tests passed\n";return 0;
 }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
