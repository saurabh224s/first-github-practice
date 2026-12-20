#include "diratlas/diratlas.hpp"
#include <system_error>
namespace diratlas {
namespace {
std::string extension_of(const std::filesystem::path& path) {
    const auto ext = path.extension().string();
    return ext.empty() ? "[no extension]" : ext;
}
void count_file(const std::filesystem::directory_entry& entry, Report& report) {
    std::error_code ec;
    const auto size = entry.file_size(ec);
    if (ec) return;
    ++report.files;
    report.bytes += size;
    ++report.extensions[extension_of(entry.path())];
}
}
Report inspect(const std::filesystem::path& root, bool recursive) {
    std::error_code ec;
    if (!std::filesystem::is_directory(root, ec) || ec) {
        throw std::filesystem::filesystem_error("not a readable directory", root,
            ec ? ec : std::make_error_code(std::errc::not_a_directory));
    }
    Report report;
    const auto options = std::filesystem::directory_options::skip_permission_denied;
    if (recursive) {
        std::filesystem::recursive_directory_iterator it(root, options, ec), end;
        if (ec) throw std::filesystem::filesystem_error("cannot open directory", root, ec);
        for (; it != end; it.increment(ec)) {
            if (ec) { ec.clear(); continue; }
            const auto& entry = *it;
            std::error_code type_error;
            if (entry.is_directory(type_error) && !type_error) ++report.directories;
            else if (entry.is_regular_file(type_error) && !type_error) count_file(entry, report);
        }
    } else {
        std::filesystem::directory_iterator it(root, options, ec), end;
        if (ec) throw std::filesystem::filesystem_error("cannot open directory", root, ec);
        for (; it != end; it.increment(ec)) {
            if (ec) { ec.clear(); continue; }
            const auto& entry = *it;
            std::error_code type_error;
            if (entry.is_directory(type_error) && !type_error) ++report.directories;
            else if (entry.is_regular_file(type_error) && !type_error) count_file(entry, report);
        }
    }
    return report;
}
}
