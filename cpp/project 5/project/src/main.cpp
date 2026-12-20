#include "cache.hpp"
#include <charconv>
#include <iostream>
#include <sstream>
#include <string>

int main(int argc, char* argv[]) {
    std::size_t capacity = 128;
    if (argc == 3 && std::string(argv[1]) == "--capacity") {
        const std::string input(argv[2]);
        const auto [end, error] = std::from_chars(input.data(), input.data() + input.size(), capacity);
        if (error != std::errc{} || end != input.data() + input.size() || capacity == 0) {
            std::cerr << "Error: capacity must be a positive integer\n";
            return 2;
        }
    } else if (argc != 1) {
        std::cerr << "Usage: cachecraft [--capacity N]\n";
        return 2;
    }
    try {
        cachecraft::Cache cache(capacity);
        std::cout << "CacheCraft ready. Commands: SET key value | GET key | DEL key | SIZE | EXIT\n";
        std::string line;
        while (std::cout << "> " && std::getline(std::cin, line)) {
            std::istringstream input(line);
            std::string command;
            input >> command;
            if (command == "EXIT") break;
            if (command == "SET") {
                std::string key;
                input >> key;
                std::string value;
                std::getline(input >> std::ws, value);
                if (key.empty() || value.empty()) { std::cout << "Usage: SET key value\n"; continue; }
                std::cout << (cache.set(key, value) ? "stored" : "updated") << '\n';
            } else if (command == "GET") {
                std::string key, extra;
                if (!(input >> key) || (input >> extra)) { std::cout << "Usage: GET key\n"; continue; }
                const auto value = cache.get(key);
                if (value) std::cout << *value << '\n'; else std::cout << "(missing)\n";
            } else if (command == "DEL") {
                std::string key, extra;
                if (!(input >> key) || (input >> extra)) { std::cout << "Usage: DEL key\n"; continue; }
                std::cout << (cache.erase(key) ? "deleted" : "(missing)") << '\n';
            } else if (command == "SIZE") std::cout << cache.size() << '/' << cache.capacity() << '\n';
            else if (!command.empty()) std::cout << "Unknown command\n";
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
