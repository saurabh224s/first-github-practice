cmake_minimum_required(VERSION 3.16)
project(GlobScout VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(globscout src/glob.cpp)
target_include_directories(globscout PUBLIC include)
target_compile_options(globscout PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(globscout-cli src/main.cpp)
target_link_libraries(globscout-cli PRIVATE globscout)
target_compile_options(globscout-cli PRIVATE -Wall -Wextra -Wpedantic -Werror)

enable_testing()
add_executable(globscout-tests tests/test_glob.cpp)
target_link_libraries(globscout-tests PRIVATE globscout)
target_compile_options(globscout-tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
add_test(NAME globscout-tests COMMAND globscout-tests)
