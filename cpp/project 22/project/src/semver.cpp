#include "semverkit/semver.hpp"
#include <algorithm>
#include <charconv>
#include <cctype>
#include <string>
namespace semverkit {
namespace {
bool valid_identifiers(std::string_view text, bool prerelease) {
    if (text.empty()) return false;
    std::size_t start = 0;
    while (start <= text.size()) {
        const auto end = text.find('.', start);
        const auto part = text.substr(start, end == std::string_view::npos ? text.size()-start : end-start);
        if (part.empty()) return false;
        bool numeric = true;
        for (unsigned char c : part) {
            if (!(std::isalnum(c) || c == '-')) return false;
            if (!std::isdigit(c)) numeric = false;
        }
        if (prerelease && numeric && part.size() > 1 && part.front() == '0') return false;
        if (end == std::string_view::npos) break;
        start = end + 1;
    }
    return true;
}
bool number(std::string_view text, std::uint64_t& value) {
    if (text.empty() || (text.size() > 1 && text.front() == '0')) return false;
    const auto result = std::from_chars(text.data(), text.data()+text.size(), value);
    return result.ec == std::errc{} && result.ptr == text.data()+text.size();
}
int compare_numeric(std::string_view a, std::string_view b) noexcept {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    const int cmp = a.compare(b);
    return cmp < 0 ? -1 : cmp > 0 ? 1 : 0;
}
bool numeric(std::string_view s) {
    return !s.empty() && std::all_of(s.begin(), s.end(), [](unsigned char c){ return std::isdigit(c); });
}
int compare_pre_id(const std::string& a, const std::string& b) noexcept {
    const bool an = numeric(a), bn = numeric(b);
    if (an && bn) return compare_numeric(a,b);
    if (an != bn) return an ? -1 : 1;
    return a < b ? -1 : a > b ? 1 : 0;
}
}
std::optional<Version> parse(std::string_view text) {
    Version v;
    const auto plus = text.find('+');
    if (plus != std::string_view::npos) {
        const auto meta = text.substr(plus+1);
        if (!valid_identifiers(meta, false)) return std::nullopt;
        v.build = std::string(meta);
        text = text.substr(0, plus);
        if (text.find('+') != std::string_view::npos) return std::nullopt;
    }
    const auto dash = text.find('-');
    if (dash != std::string_view::npos) {
        const auto pre = text.substr(dash+1);
        if (!valid_identifiers(pre, true)) return std::nullopt;
        std::size_t start = 0;
        while (start <= pre.size()) {
            const auto end = pre.find('.', start);
            v.prerelease.emplace_back(pre.substr(start, end == std::string_view::npos ? pre.size()-start : end-start));
            if (end == std::string_view::npos) break;
            start = end+1;
        }
        text = text.substr(0, dash);
    }
    const auto first = text.find('.');
    if (first == std::string_view::npos) return std::nullopt;
    const auto second = text.find('.', first+1);
    if (second == std::string_view::npos || text.find('.', second+1) != std::string_view::npos) return std::nullopt;
    if (!number(text.substr(0,first),v.major) ||
        !number(text.substr(first+1,second-first-1),v.minor) ||
        !number(text.substr(second+1),v.patch)) return std::nullopt;
    return v;
}
int compare(const Version& a, const Version& b) noexcept {
    if (a.major != b.major) return a.major < b.major ? -1 : 1;
    if (a.minor != b.minor) return a.minor < b.minor ? -1 : 1;
    if (a.patch != b.patch) return a.patch < b.patch ? -1 : 1;
    if (a.prerelease.empty() != b.prerelease.empty()) return a.prerelease.empty() ? 1 : -1;
    for (std::size_t i=0; i<std::min(a.prerelease.size(),b.prerelease.size()); ++i) {
        const int c=compare_pre_id(a.prerelease[i],b.prerelease[i]);
        if (c) return c;
    }
    return a.prerelease.size() < b.prerelease.size() ? -1 : a.prerelease.size() > b.prerelease.size() ? 1 : 0;
}
} // namespace semverkit
