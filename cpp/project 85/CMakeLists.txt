cmake_minimum_required(VERSION 3.20)
project(ByteBinarySearch VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    set(PROJECT_WARNINGS /W4 /WX)
else()
    set(PROJECT_WARNINGS -Wall -Wextra -Wpedantic -Werror)
endif()

add_library(byte_binary_search src/byte_binary_search.cpp)
target_include_directories(byte_binary_search PUBLIC include)
target_compile_options(byte_binary_search PRIVATE ${PROJECT_WARNINGS})

add_executable(byte_binary_search_demo src/main.cpp)
target_link_libraries(byte_binary_search_demo PRIVATE byte_binary_search)
target_compile_options(byte_binary_search_demo PRIVATE ${PROJECT_WARNINGS})

enable_testing()
add_executable(test_byte_binary_search tests/test_byte_binary_search.cpp)
target_link_libraries(test_byte_binary_search PRIVATE byte_binary_search)
target_compile_options(test_byte_binary_search PRIVATE ${PROJECT_WARNINGS})
add_test(NAME byte_binary_search_regression COMMAND test_byte_binary_search)
