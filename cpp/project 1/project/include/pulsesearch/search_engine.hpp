#pragma once
#include <cstddef>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>
namespace pulsesearch {
struct SearchResult { std::filesystem::path path; double score{}; std::string preview; };
class SearchEngine {
public:
 std::size_t index_directory(const std::filesystem::path& root);
 [[nodiscard]] std::vector<SearchResult> search(const std::string& query, std::size_t limit=10) const;
 [[nodiscard]] std::size_t document_count() const noexcept;
private:
 struct Document { std::filesystem::path path; std::string content; std::unordered_map<std::string,std::size_t> term_frequency; std::size_t length{}; };
 std::vector<Document> documents_;
 std::unordered_map<std::string,std::size_t> document_frequency_;
 static std::vector<std::string> tokenize(const std::string& text);
 void add_document(const std::filesystem::path& path, std::string content);
};
}