cmake_minimum_required(VERSION 3.16)
project(spanish_compiler_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(spl_core
    src/lexer.cpp
    src/analyzer.cpp
    src/interpreter.cpp
)
target_include_directories(spl_core PUBLIC include)
if(NOT MSVC)
    target_compile_options(spl_core PRIVATE -Wall -Wextra)
endif()

add_executable(spl_compiler src/main.cpp)
target_link_libraries(spl_compiler PRIVATE spl_core)

enable_testing()
add_executable(test_compiler tests/test_compiler.cpp)
target_link_libraries(test_compiler PRIVATE spl_core)
add_test(NAME compiler_unit_tests COMMAND test_compiler)
