cmake_minimum_required(VERSION 3.20)
project(ByteOrder VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

add_library(byteorder src/byteorder.cpp)
target_include_directories(byteorder PUBLIC include)

add_executable(byteorder_cli src/main.cpp)
target_link_libraries(byteorder_cli PRIVATE byteorder)
set_target_properties(byteorder_cli PROPERTIES OUTPUT_NAME byteorder)

enable_testing()
add_executable(byteorder_tests tests/test_byteorder.cpp)
target_link_libraries(byteorder_tests PRIVATE byteorder)
add_test(NAME byteorder_tests COMMAND byteorder_tests)
