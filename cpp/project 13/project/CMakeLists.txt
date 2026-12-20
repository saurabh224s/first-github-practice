cmake_minimum_required(VERSION 3.16)
project(LineScout VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(linescout_lib src/search.cpp)
target_include_directories(linescout_lib PUBLIC include)
target_compile_options(linescout_lib PRIVATE
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
)

add_executable(linescout src/main.cpp)
target_link_libraries(linescout PRIVATE linescout_lib)
target_compile_options(linescout PRIVATE
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
)

include(CTest)
if(BUILD_TESTING)
  add_executable(linescout_tests tests/search_tests.cpp)
  target_link_libraries(linescout_tests PRIVATE linescout_lib)
  target_compile_options(linescout_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
  )
  add_test(NAME linescout_tests COMMAND linescout_tests)
endif()
