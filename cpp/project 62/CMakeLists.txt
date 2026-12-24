cmake_minimum_required(VERSION 3.20)
project(ByteHeapSort LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_heap_sort src/byte_heap_sort.cpp)
target_include_directories(byte_heap_sort PUBLIC include)

add_executable(byte_heap_sort_demo src/main.cpp)
target_link_libraries(byte_heap_sort_demo PRIVATE byte_heap_sort)

add_executable(byte_heap_sort_tests tests/test_byte_heap_sort.cpp)
target_link_libraries(byte_heap_sort_tests PRIVATE byte_heap_sort)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target byte_heap_sort byte_heap_sort_demo byte_heap_sort_tests)
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endforeach()
endif()

enable_testing()
add_test(NAME byte_heap_sort_tests COMMAND byte_heap_sort_tests)
