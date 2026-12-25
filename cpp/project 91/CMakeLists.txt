cmake_minimum_required(VERSION 3.20)
project(BytePositionSeek LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_position_seek
    src/byte_position_seek.cpp
    ../project\\ 89/src/byte_position_select.cpp)
target_include_directories(byte_position_seek PUBLIC include "../project 89/include")

if(MSVC)
    target_compile_options(byte_position_seek PRIVATE /W4 /WX)
else()
    target_compile_options(byte_position_seek PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

add_executable(byte_position_seek_demo src/main.cpp)
target_link_libraries(byte_position_seek_demo PRIVATE byte_position_seek)

add_executable(test_byte_position_seek tests/test_byte_position_seek.cpp)
target_link_libraries(test_byte_position_seek PRIVATE byte_position_seek)

if(MSVC)
    target_compile_options(byte_position_seek_demo PRIVATE /W4 /WX)
    target_compile_options(test_byte_position_seek PRIVATE /W4 /WX)
else()
    target_compile_options(byte_position_seek_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)
    target_compile_options(test_byte_position_seek PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

enable_testing()
add_test(NAME byte_position_seek_regression COMMAND test_byte_position_seek)
