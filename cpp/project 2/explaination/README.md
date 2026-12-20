# TaskForge Explained — Beginner to Advanced

## 1. What is TaskForge?
TaskForge is a small task manager that runs in a terminal. Unlike a program that stores tasks only in memory, TaskForge saves them in a SQLite database, so tasks remain after the program exits.

## 2. Understand the command line
The first argument is the database filename. The second is the operation:
- `add` creates a task.
- `list` displays saved tasks.
- `done` changes a task's completion flag.
- `delete` removes a task.

Task IDs identify individual rows. The ID is not the task's position in the current output.

## 3. Understand SQLite
SQLite is an embedded relational database. It stores data in a local file and does not require a separate database server. A table stores rows with named columns. TaskForge creates its table automatically the first time it opens a database.

## 4. C++ design concepts
- **Header/source separation:** the header declares the public API; the source file implements it.
- **RAII:** the database connection and prepared statements are released by object destructors.
- **Const correctness:** `list_tasks()` promises not to mutate the TaskStore object.
- **Exceptions:** database and invalid-input failures are reported as exceptions and converted to readable CLI errors at the program boundary.
- **Standard library:** filesystem, strings, vectors, and `std::from_chars` support portable path handling, data ownership, and strict numeric parsing.

## 5. Why prepared statements matter
Task titles are user-controlled input. Prepared statements keep SQL structure separate from values. TaskForge binds titles and IDs as parameters rather than building SQL by concatenating user text, reducing SQL-injection risk and handling quoting correctly.

## 6. Follow the add operation
The CLI joins the title arguments, calls `TaskStore::add_task`, and the store validates the title. It prepares an INSERT statement, binds the title, executes it, and returns SQLite's generated row ID.

## 7. Testing strategy
The test suite uses an in-memory database for CRUD and validation checks, then a temporary file-backed database to verify that a task survives closing and reopening the connection. It checks empty initial state, blank-title rejection, ID generation, insertion, ordering, timestamps, completion state, missing IDs, deletion, and preservation of remaining tasks. Temporary test data is removed after the test.

## 8. Advanced improvements
1. Add database transactions for multi-operation workflows.
2. Introduce schema versioning and safe migrations.
3. Add due dates, priorities, tags, and filtered queries.
4. Add backup/export and import with validation.
5. Add database encryption only with a carefully reviewed supported library and documented key management.
6. Add performance tests using large generated task sets.

## 9. Security and privacy
TaskForge stores task titles in plaintext in the selected database file. Protect that file with normal operating-system permissions. Do not store secrets in task titles. The application has no network code.
