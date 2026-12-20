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
        std::ofstream d(root / "long.md");
        d << std::string(200, 'x');
        std::ofstream ignored(root / "skip.csv");
        ignored << "memory management";
    }

    try {
        pulsesearch::SearchEngine engine;
        check(engine.index_directory(root) == 4,
              "recursive index should include only four txt/md files");
        check(engine.document_count() == 4,
              "document_count should report four documents");

        const auto found = engine.search("MEMORY management");
        check(!found.empty(), "case-insensitive query should return a result");
        check(found.front().path.filename() == "cpp.txt",
              "most relevant document should rank first");
        check(found.front().score > 0.0, "matching score should be positive");
        check(found.front().preview.find("C++ systems") == 0,
              "preview should begin with document content");

        const auto long_result = engine.search(std::string(200, 'x'));
        check(!long_result.empty(), "long document should be searchable");
        check(long_result.front().preview.size() == 183,
              "long previews should be limited to 180 characters plus ellipsis");
        check(long_result.front().preview.ends_with("..."),
              "truncated preview should end with an ellipsis");

        check(engine.search("  !!!  ").empty(),
              "punctuation-only query should return no results");
        check(engine.search("absentword").empty(),
              "unknown term should return no results");
        check(engine.search("memory", 0).empty(),
              "zero result limit should return no results");
        check(engine.search("python", 1).size() == 1,
              "result limit should be applied");

        check(engine.index_directory(root / "nested") == 1,
              "re-indexing a valid subdirectory should replace the old index");
        check(engine.document_count() == 1,
              "re-indexing should not retain stale documents");
        check(engine.search("python").size() == 1,
              "replacement index should remain searchable");
        check(engine.search("memory").empty(),
              "terms from the previous index should be removed");

        check(engine.index_directory(root / "missing") == 0,
              "missing directory should return zero");
        check(engine.document_count() == 0,
              "re-indexing a missing directory should clear stale documents");
    } catch (...) {
        fs::remove_all(root);
        throw;
    }

    fs::remove_all(root);
    std::cout << "All PulseSearch tests passed.\n";
}
