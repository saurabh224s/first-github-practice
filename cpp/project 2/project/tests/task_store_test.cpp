#include "taskforge/task_store.hpp"

#include <filesystem>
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
    {
        taskforge::TaskStore store(":memory:");
        check(store.list_tasks().empty(), "new database should contain no tasks");

        bool rejected_empty = false;
        try {
            (void)store.add_task("   ");
        } catch (const std::invalid_argument&) {
            rejected_empty = true;
        }
        check(rejected_empty, "blank task titles should be rejected");

        const auto first_id = store.add_task("Read about C++20");
        const auto second_id = store.add_task("Build a local-first application");
        check(first_id > 0 && second_id > first_id, "task IDs should increase");

        auto tasks = store.list_tasks();
        check(tasks.size() == 2, "both inserted tasks should be listed");
        check(tasks.front().title == "Read about C++20", "tasks should be ordered by ID");
        check(!tasks.front().completed, "new tasks should be incomplete");
        check(!tasks.front().created_at.empty(), "creation timestamp should be populated");

        check(store.mark_completed(first_id), "existing task should be marked complete");
        check(!store.mark_completed(999999), "unknown task ID should return false");
        tasks = store.list_tasks();
        check(tasks.front().completed, "completed state should be persisted");

        check(store.delete_task(second_id), "existing task should be deleted");
        check(!store.delete_task(second_id), "deleting a missing task should return false");
        tasks = store.list_tasks();
        check(tasks.size() == 1 && tasks.front().id == first_id,
              "delete should preserve the remaining task");
    }

    const auto database_path = fs::temp_directory_path() / "taskforge-persistence-test.db";
    fs::remove(database_path);
    try {
        std::int64_t saved_id{};
        {
            taskforge::TaskStore store(database_path);
            saved_id = store.add_task("Survive process restart");
        }
        {
            taskforge::TaskStore reopened(database_path);
            const auto tasks = reopened.list_tasks();
            check(tasks.size() == 1, "file-backed database should retain tasks after reopen");
            check(tasks.front().id == saved_id, "reopened task should retain its ID");
            check(tasks.front().title == "Survive process restart",
                  "reopened task should retain its title");
        }
    } catch (...) {
        fs::remove(database_path);
        throw;
    }
    fs::remove(database_path);

    std::cout << "All TaskForge tests passed.\n";
}
