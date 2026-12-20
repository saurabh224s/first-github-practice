#include "taskforge/task_store.hpp"

#include <sqlite3.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

namespace taskforge {
namespace {

void check_sqlite(int code, sqlite3* database, const char* operation) {
    if (code != SQLITE_OK && code != SQLITE_DONE && code != SQLITE_ROW) {
        const std::string detail = database ? sqlite3_errmsg(database) : sqlite3_errstr(code);
        throw std::runtime_error(std::string(operation) + ": " + detail);
    }
}

class Statement {
public:
    Statement(sqlite3* database, const char* sql) : database_(database) {
        check_sqlite(sqlite3_prepare_v2(database_, sql, -1, &statement_, nullptr),
                     database_, "prepare SQL statement");
    }
    ~Statement() { sqlite3_finalize(statement_); }
    Statement(const Statement&) = delete;
    Statement& operator=(const Statement&) = delete;

    sqlite3_stmt* get() const noexcept { return statement_; }

private:
    sqlite3* database_{};
    sqlite3_stmt* statement_{};
};

void bind_id(sqlite3* database, sqlite3_stmt* statement, std::int64_t id) {
    check_sqlite(sqlite3_bind_int64(statement, 1, id), database, "bind task ID");
}

} // namespace

TaskStore::TaskStore(const std::filesystem::path& database_path) {
    const std::string filename = database_path.string();
    const int code = sqlite3_open(filename.c_str(), &database_);
    if (code != SQLITE_OK) {
        const std::string detail = database_ ? sqlite3_errmsg(database_) : sqlite3_errstr(code);
        if (database_) sqlite3_close(database_);
        database_ = nullptr;
        throw std::runtime_error("open task database: " + detail);
    }

    constexpr const char* schema =
        "CREATE TABLE IF NOT EXISTS tasks ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "title TEXT NOT NULL CHECK(length(trim(title)) > 0),"
        "completed INTEGER NOT NULL DEFAULT 0 CHECK(completed IN (0, 1)),"
        "created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP"
        ");";
    char* error = nullptr;
    const int schema_code = sqlite3_exec(database_, schema, nullptr, nullptr, &error);
    if (schema_code != SQLITE_OK) {
        const std::string detail = error ? error : sqlite3_errmsg(database_);
        sqlite3_free(error);
        sqlite3_close(database_);
        database_ = nullptr;
        throw std::runtime_error("initialize task database: " + detail);
    }
}

TaskStore::~TaskStore() {
    if (database_) sqlite3_close(database_);
}

std::int64_t TaskStore::add_task(const std::string& title) {
    if (title.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("task title must not be empty");
    }
    Statement statement(database_,
        "INSERT INTO tasks(title) VALUES(?1);");
    check_sqlite(sqlite3_bind_text(statement.get(), 1, title.c_str(),
                                   static_cast<int>(title.size()), SQLITE_TRANSIENT),
                 database_, "bind task title");
    check_sqlite(sqlite3_step(statement.get()), database_, "insert task");
    return sqlite3_last_insert_rowid(database_);
}

std::vector<Task> TaskStore::list_tasks() const {
    Statement statement(database_,
        "SELECT id, title, completed, created_at FROM tasks ORDER BY id ASC;");
    std::vector<Task> tasks;
    for (;;) {
        const int code = sqlite3_step(statement.get());
        if (code == SQLITE_DONE) break;
        check_sqlite(code, database_, "list tasks");
        const auto* title = sqlite3_column_text(statement.get(), 1);
        const auto* created = sqlite3_column_text(statement.get(), 3);
        tasks.push_back({
            sqlite3_column_int64(statement.get(), 0),
            title ? reinterpret_cast<const char*>(title) : "",
            sqlite3_column_int(statement.get(), 2) != 0,
            created ? reinterpret_cast<const char*>(created) : ""
        });
    }
    return tasks;
}

bool TaskStore::mark_completed(std::int64_t id) {
    Statement statement(database_,
        "UPDATE tasks SET completed = 1 WHERE id = ?1;");
    bind_id(database_, statement.get(), id);
    check_sqlite(sqlite3_step(statement.get()), database_, "complete task");
    return sqlite3_changes(database_) > 0;
}

bool TaskStore::delete_task(std::int64_t id) {
    Statement statement(database_, "DELETE FROM tasks WHERE id = ?1;");
    bind_id(database_, statement.get(), id);
    check_sqlite(sqlite3_step(statement.get()), database_, "delete task");
    return sqlite3_changes(database_) > 0;
}

} // namespace taskforge
