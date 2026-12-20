cmake_minimum_required(VERSION 3.20)
project(CidrCalc VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cidrcalc src/cidrcalc.cpp)
target_include_directories(cidrcalc PUBLIC include)

add_executable(cidrcalc-cli src/main.cpp)
target_link_libraries(cidrcalc-cli PRIVATE cidrcalc)

include(CTest)
if(BUILD_TESTING)
  add_executable(cidrcalc-tests tests/test_cidrcalc.cpp)
  target_link_libraries(cidrcalc-tests PRIVATE cidrcalc)
  add_test(NAME cidrcalc-tests COMMAND cidrcalc-tests)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  foreach(target cidrcalc cidrcalc-cli)
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endforeach()
  if(BUILD_TESTING)
    target_compile_options(cidrcalc-tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()
