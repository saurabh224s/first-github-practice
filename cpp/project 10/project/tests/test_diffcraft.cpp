#include "diffcraft.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>
static void require(bool ok, const char* message) { if (!ok) throw std::runtime_error(message); }
int main() {
    try {
        using diffcraft::compare;
        require(compare({}, {}).empty(), "empty inputs");
        require(compare({"same"}, {"same"}) == std::vector<std::string>{" same"}, "identical");
        require(compare({"old"}, {"new"}) == (std::vector<std::string>{"-old", "+new"}), "replace");
        require(compare({"a","b"}, {"a","x","b"}) == (std::vector<std::string>{" a","+x"," b"}), "insert");
        require(compare({"a","x","b"}, {"a","b"}) == (std::vector<std::string>{" a","-x"," b"}), "delete");
        require(compare({"a","b"}, {}) == (std::vector<std::string>{"-a","-b"}), "delete all");
        require(compare({}, {"a","b"}) == (std::vector<std::string>{"+a","+b"}), "insert all");
        bool limited = false;
        try { (void)compare({"a","b"}, {"c","d"}, 2); }
        catch (const std::length_error&) { limited = true; }
        require(limited, "cell limit");
        std::cout << "All DiffCraft tests passed\n"; return 0;
    } catch (const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n'; return 1;
    }
}
