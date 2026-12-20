#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

struct sqlite3;

namespace taskforge {

struct Task {
    std::int64_t id{};
    std::string title;
    bool completed{};
    std::string created_at;
};

class TaskStore {
public:
    explicit TaskStore(const std::filesystem::path& database_path);
    ~TaskStore();

    TaskStore(const TaskStore&) = delete;
    TaskStore& operator=(const TaskStore&) = delete;
    TaskStore(TaskStore&&) = delete;
    TaskStore& operator=(TaskStore&&) = delete;

    std::int64_t add_task(const std::string& title);
    [[nodiscard]] std::vector<Task> list_tasks() const;
    bool mark_completed(std::int64_t id);
    bool delete_task(std::int64_t id);

private:
    sqlite3* database_{};
};

} // namespace taskforge
