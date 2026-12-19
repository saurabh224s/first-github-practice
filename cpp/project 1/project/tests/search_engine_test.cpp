#include "pulsesearch/search_engine.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
void check(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}
}

int main() {
    namespace fs = std::filesystem;
    const auto root = fs::temp_directory_path() / "pulsesearch-test-corpus";
    fs::remove_all(root);
    fs::create_directories(root / "nested");
    {
        std::ofstream a(root / "cpp.txt");
        a << "C++ systems programming uses memory management and fast algorithms.";
        std::ofstream b(root / "nested" / "python.md");
        b << "Python supports data science and machine learning.";
        std::ofstream c(root / "other.txt");
        c << "Gardening soil plants flowers.";
        std::ofstream ignored(root / "skip.csv");
        ignored << "memory management";
    }

    try {
        pulsesearch::SearchEngine engine;
        check(engine.index_directory(root) == 3, "recursive index should include only three txt/md files");
        check(engine.document_count() == 3, "document_count should report three documents");
        const auto found = engine.search("MEMORY management");
        check(!found.empty(), "case-insensitive query should return a result");
        check(found.front().path.filename() == "cpp.txt", "most relevant document should rank first");
        check(found.front().score > 0.0, "matching score should be positive");
        check(engine.search("  !!!  ").empty(), "punctuation-only query should return no results");
        check(engine.search("absentword").empty(), "unknown term should return no results");
        check(engine.search("memory", 0).empty(), "zero result limit should return no results");
        check(engine.search("python", 1).size() == 1, "result limit should be applied");
        check(engine.index_directory(root / "missing") == 0, "missing directory should return zero");
        check(engine.document_count() == 0, "re-indexing missing directory should clear stale documents");
    } catch (...) {
        fs::remove_all(root);
        throw;
    }
    fs::remove_all(root);
    std::cout << "All PulseSearch tests passed.\n";
}