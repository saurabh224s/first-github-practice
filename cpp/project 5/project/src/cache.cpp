#include "cache.hpp"
#include <stdexcept>
#include <utility>

namespace cachecraft {
Cache::Cache(std::size_t capacity, Now now) : capacity_(capacity), now_(std::move(now)) {
    if (capacity_ == 0) throw std::invalid_argument("cache capacity must be greater than zero");
    if (!now_) throw std::invalid_argument("clock function must be valid");
}
void Cache::remove_entry(std::unordered_map<std::string, Entry>::iterator it) {
    most_recent_first_.erase(it->second.recency);
    entries_.erase(it);
}
void Cache::purge_expired(TimePoint now) {
    for (auto it = entries_.begin(); it != entries_.end();) {
        if (it->second.expires_at && now >= *it->second.expires_at) {
            auto expired = it++;
            remove_entry(expired);
        } else ++it;
    }
}
bool Cache::set(std::string key, std::string value,
                std::optional<std::chrono::milliseconds> ttl) {
    if (key.empty()) throw std::invalid_argument("key must not be empty");
    if (ttl && ttl->count() <= 0) throw std::invalid_argument("TTL must be positive");
    std::lock_guard lock(mutex_);
    const auto now = now_();
    purge_expired(now);
    const auto expiry = ttl ? std::optional<TimePoint>(now + *ttl) : std::nullopt;
    auto found = entries_.find(key);
    if (found != entries_.end()) {
        found->second.value = std::move(value);
        found->second.expires_at = expiry;
        most_recent_first_.splice(most_recent_first_.begin(), most_recent_first_, found->second.recency);
        found->second.recency = most_recent_first_.begin();
        return false;
    }
    if (entries_.size() == capacity_) {
        const auto& least_recent = most_recent_first_.back();
        entries_.erase(least_recent);
        most_recent_first_.pop_back();
    }
    most_recent_first_.push_front(key);
    entries_.emplace(std::move(key), Entry{std::move(value), expiry, most_recent_first_.begin()});
    return true;
}
std::optional<std::string> Cache::get(const std::string& key) {
    std::lock_guard lock(mutex_);
    const auto now = now_();
    auto found = entries_.find(key);
    if (found == entries_.end()) return std::nullopt;
    if (found->second.expires_at && now >= *found->second.expires_at) {
        remove_entry(found);
        return std::nullopt;
    }
    most_recent_first_.splice(most_recent_first_.begin(), most_recent_first_, found->second.recency);
    found->second.recency = most_recent_first_.begin();
    return found->second.value;
}
bool Cache::erase(const std::string& key) {
    std::lock_guard lock(mutex_);
    auto found = entries_.find(key);
    if (found == entries_.end()) return false;
    remove_entry(found);
    return true;
}
std::size_t Cache::size() {
    std::lock_guard lock(mutex_);
    purge_expired(now_());
    return entries_.size();
}
std::size_t Cache::capacity() const noexcept { return capacity_; }
} // namespace cachecraft
