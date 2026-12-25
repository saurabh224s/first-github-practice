cmake_minimum_required(VERSION 3.20)
project(ByteDistinctWindow LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_distinct_window
    src/byte_distinct_window.cpp
    "../project 89/src/byte_position_select.cpp")
target_include_directories(byte_distinct_window PUBLIC include "../project 89/include")

if(MSVC)
    target_compile_options(byte_distinct_window PRIVATE /W4 /WX)
else()
    target_compile_options(byte_distinct_window PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

add_executable(byte_distinct_window_demo src/main.cpp)
target_link_libraries(byte_distinct_window_demo PRIVATE byte_distinct_window)

add_executable(test_byte_distinct_window tests/test_byte_distinct_window.cpp)
target_link_libraries(test_byte_distinct_window PRIVATE byte_distinct_window)

if(MSVC)
    target_compile_options(byte_distinct_window_demo PRIVATE /W4 /WX)
    target_compile_options(test_byte_distinct_window PRIVATE /W4 /WX)
else()
    target_compile_options(byte_distinct_window_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)
    target_compile_options(test_byte_distinct_window PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

enable_testing()
add_test(NAME byte_distinct_window_regression COMMAND test_byte_distinct_window)
