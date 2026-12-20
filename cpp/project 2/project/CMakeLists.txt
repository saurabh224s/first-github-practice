cmake_minimum_required(VERSION 3.20)
project(TaskForge VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SQLite3 REQUIRED)

add_library(taskforge_lib src/task_store.cpp)
target_include_directories(taskforge_lib PUBLIC include)
target_link_libraries(taskforge_lib PUBLIC SQLite::SQLite3)

add_executable(taskforge src/main.cpp)
target_link_libraries(taskforge PRIVATE taskforge_lib)

include(CTest)
if(BUILD_TESTING)
    add_executable(taskforge_tests tests/task_store_test.cpp)
    target_link_libraries(taskforge_tests PRIVATE taskforge_lib)
    add_test(NAME task_store_tests COMMAND taskforge_tests)
endif()
