# Project 2 Summary — TaskForge

TaskForge is a local-first command-line task manager written in C++20. It stores tasks in a SQLite database on the user's device and supports adding, listing, completing, and deleting tasks.

## Features
- Persistent local SQLite storage.
- Add tasks with multi-word titles.
- List tasks in creation order with completion state and timestamp.
- Mark tasks complete and delete tasks by ID.
- Prepared SQL statements for user-supplied values.
- Input validation and clear command-line errors.
- In-memory SQLite tests, so the test suite does not create user data.

## Requirements
- C++20 compiler.
- CMake 3.20 or newer.
- SQLite 3 development library and headers.

## Privacy and scope
TaskForge does not connect to a server or upload task data. The database file is stored at the path supplied on the command line. This first version is a single-user CLI; it does not yet provide due dates, priorities, tags, synchronization, encryption, or a graphical interface.

## Example
`taskforge tasks.db add "Prepare project proposal"`
