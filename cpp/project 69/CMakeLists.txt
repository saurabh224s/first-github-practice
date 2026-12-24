cmake_minimum_required(VERSION 3.20)
project(ByteEntropy LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(byte_entropy src/byte_entropy.cpp)
target_include_directories(byte_entropy PUBLIC include)
target_compile_options(byte_entropy PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(byte_entropy_demo src/main.cpp)
target_link_libraries(byte_entropy_demo PRIVATE byte_entropy)
target_compile_options(byte_entropy_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)

enable_testing()
add_executable(test_byte_entropy tests/test_byte_entropy.cpp)
target_link_libraries(test_byte_entropy PRIVATE byte_entropy)
target_compile_options(test_byte_entropy PRIVATE -Wall -Wextra -Wpedantic -Werror)
add_test(NAME byte_entropy_regression COMMAND test_byte_entropy)
