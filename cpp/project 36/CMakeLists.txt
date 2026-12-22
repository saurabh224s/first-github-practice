cmake_minimum_required(VERSION 3.20)
project(CRC32Kit VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(crc32kit src/crc32.cpp)
target_include_directories(crc32kit PUBLIC include)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(crc32kit PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

add_executable(crc32kit_cli src/main.cpp)
target_link_libraries(crc32kit_cli PRIVATE crc32kit)
set_target_properties(crc32kit_cli PROPERTIES OUTPUT_NAME crc32kit)

include(CTest)
if(BUILD_TESTING)
  add_executable(crc32kit_tests tests/test_crc32.cpp)
  target_link_libraries(crc32kit_tests PRIVATE crc32kit)
  add_test(NAME crc32kit_regressions COMMAND crc32kit_tests)
endif()
