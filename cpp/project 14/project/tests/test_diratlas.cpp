#include "diratlas/diratlas.hpp"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
namespace fs = std::filesystem;
void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(1);
    }
}
int main() {
    const auto root = fs::temp_directory_path() / "diratlas-test-fixture";
    fs::remove_all(root);
    fs::create_directories(root / "nested");
    { std::ofstream out(root / "a.txt", std::ios::binary); out << "hello"; }
    { std::ofstream out(root / "nested" / "b.bin", std::ios::binary); out << "1234567"; }
    { std::ofstream out(root / "README", std::ios::binary); out << "x"; }
    const auto shallow = diratlas::inspect(root, false);
    require(shallow.files == 2, "shallow file count");
    require(shallow.directories == 1, "shallow directory count");
    require(shallow.bytes == 6, "shallow byte count");
    require(shallow.extensions.at(".txt") == 1, "txt extension count");
    require(shallow.extensions.at("[no extension]") == 1, "extensionless count");
    const auto deep = diratlas::inspect(root, true);
    require(deep.files == 3, "recursive file count");
    require(deep.directories == 1, "recursive directory count");
    require(deep.bytes == 13, "recursive byte count");
    require(deep.extensions.at(".bin") == 1, "bin extension count");
    bool threw = false;
    try { (void)diratlas::inspect(root / "missing", false); }
    catch (const fs::filesystem_error&) { threw = true; }
    require(threw, "missing directory throws filesystem_error");
    fs::remove_all(root);
}
