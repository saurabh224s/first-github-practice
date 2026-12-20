#pragma once
#include <chrono>
#include <cstddef>
#include <functional>
#include <list>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>

namespace cachecraft {
class Cache {
public:
    using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;
    using Now = std::function<TimePoint()>;
    explicit Cache(std::size_t capacity, Now now = [] { return Clock::now(); });
    bool set(std::string key, std::string value,
             std::optional<std::chrono::milliseconds> ttl = std::nullopt);
    std::optional<std::string> get(const std::string& key);
    bool erase(const std::string& key);
    std::size_t size();
    std::size_t capacity() const noexcept;
private:
    struct Entry {
        std::string value;
        std::optional<TimePoint> expires_at;
        std::list<std::string>::iterator recency;
    };
    void remove_entry(std::unordered_map<std::string, Entry>::iterator it);
    void purge_expired(TimePoint now);
    const std::size_t capacity_;
    Now now_;
    mutable std::mutex mutex_;
    std::list<std::string> most_recent_first_;
    std::unordered_map<std::string, Entry> entries_;
};
} // namespace cachecraft
