cmake_minimum_required(VERSION 3.20)
project(ByteWindowMode LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_window_mode
    src/byte_window_mode.cpp
    "../project 94/src/byte_window_frequency.cpp"
    "../project 89/src/byte_position_select.cpp")
target_include_directories(byte_window_mode PUBLIC
    include
    "../project 94/include"
    "../project 89/include")

if(MSVC)
    target_compile_options(byte_window_mode PRIVATE /W4 /WX)
else()
    target_compile_options(byte_window_mode PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

add_executable(byte_window_mode_demo src/main.cpp)
target_link_libraries(byte_window_mode_demo PRIVATE byte_window_mode)

add_executable(test_byte_window_mode tests/test_byte_window_mode.cpp)
target_link_libraries(test_byte_window_mode PRIVATE byte_window_mode)

if(MSVC)
    target_compile_options(byte_window_mode_demo PRIVATE /W4 /WX)
    target_compile_options(test_byte_window_mode PRIVATE /W4 /WX)
else()
    target_compile_options(byte_window_mode_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)
    target_compile_options(test_byte_window_mode PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

enable_testing()
add_test(NAME byte_window_mode_regression COMMAND test_byte_window_mode)
