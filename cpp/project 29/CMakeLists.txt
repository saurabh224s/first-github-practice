cmake_minimum_required(VERSION 3.20)
project(FileStamp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(filestamp_lib project/filestamp.cpp)
target_include_directories(filestamp_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/project)
target_compile_options(filestamp_lib PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>)

add_executable(filestamp project/main.cpp)
target_link_libraries(filestamp PRIVATE filestamp_lib)
target_compile_options(filestamp PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>)

include(CTest)
if(BUILD_TESTING)
  add_executable(filestamp_tests tests/test_filestamp.cpp)
  target_link_libraries(filestamp_tests PRIVATE filestamp_lib)
  target_compile_options(filestamp_tests PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>)
  add_test(NAME filestamp_tests COMMAND filestamp_tests)
endif()
