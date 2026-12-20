# TaskForge — Working and Structure

## Architecture
The executable is a thin command-line adapter over the `TaskStore` library. The store owns the SQLite connection and exposes task operations to the CLI and tests.

```text
User command
    |
    v
src/main.cpp  -- validates command and arguments
    |
    v
TaskStore API
    |
    v
src/task_store.cpp -- prepared SQL statements
    |
    v
SQLite database file
```

## Data model
The `tasks` table contains:
- `id`: auto-incrementing integer primary key.
- `title`: required non-blank text.
- `completed`: integer constrained to 0 or 1.
- `created_at`: SQLite UTC timestamp created by `CURRENT_TIMESTAMP`.

## Important implementation choices
- SQL parameters are bound through prepared statements; titles and IDs are not concatenated into SQL text.
- A small statement wrapper finalizes every prepared statement through RAII.
- The database connection is closed by `TaskStore`'s destructor.
- Unknown task IDs return `false` instead of being treated as successful updates.
- Tests use SQLite's `:memory:` database for isolation and repeatability.

## Complexity
Listing tasks is O(n) in the number of stored tasks. Inserts, updates, and deletes use indexed primary-key operations and are typically O(log n) with SQLite's B-tree storage, excluding database I/O overhead.

## Extension points
A future version can add transactions for multi-step operations, schema migrations, due dates and indexes, filtering, export/import, and a UI without changing the CLI's basic storage boundary.
