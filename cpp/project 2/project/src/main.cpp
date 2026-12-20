#include "taskforge/task_store.hpp"

#include <charconv>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void print_usage(const char* executable) {
    std::cout << "TaskForge — local SQLite task manager\n"
              << "Usage:\n"
              << "  " << executable << " <database> add <task title...>\n"
              << "  " << executable << " <database> list\n"
              << "  " << executable << " <database> done <task-id>\n"
              << "  " << executable << " <database> delete <task-id>\n";
}

std::int64_t parse_id(const char* value) {
    std::int64_t id{};
    const std::string input(value);
    const auto [end, error] = std::from_chars(input.data(), input.data() + input.size(), id);
    if (error != std::errc{} || end != input.data() + input.size() || id <= 0) {
        throw std::invalid_argument("task ID must be a positive integer");
    }
    return id;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc < 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    try {
        taskforge::TaskStore store(argv[1]);
        const std::string command = argv[2];

        if (command == "add") {
            if (argc < 4) throw std::invalid_argument("add requires a task title");
            std::string title;
            for (int i = 3; i < argc; ++i) {
                if (!title.empty()) title += ' ';
                title += argv[i];
            }
            const auto id = store.add_task(title);
            std::cout << "Added task #" << id << ": " << title << '\n';
        } else if (command == "list") {
            const auto tasks = store.list_tasks();
            if (tasks.empty()) {
                std::cout << "No tasks yet. Add one with the 'add' command.\n";
                return EXIT_SUCCESS;
            }
            for (const auto& task : tasks) {
                std::cout << (task.completed ? "[x] " : "[ ] ")
                          << '#' << task.id << " " << task.title
                          << " (created " << task.created_at << ")\n";
            }
        } else if (command == "done") {
            if (argc != 4) throw std::invalid_argument("done requires exactly one task ID");
            if (!store.mark_completed(parse_id(argv[3]))) {
                std::cerr << "Task not found.\n";
                return EXIT_FAILURE;
            }
            std::cout << "Task marked complete.\n";
        } else if (command == "delete") {
            if (argc != 4) throw std::invalid_argument("delete requires exactly one task ID");
            if (!store.delete_task(parse_id(argv[3]))) {
                std::cerr << "Task not found.\n";
                return EXIT_FAILURE;
            }
            std::cout << "Task deleted.\n";
        } else {
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
