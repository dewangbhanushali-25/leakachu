
cmake_minimum_required(VERSION 3.16)

project(MemScope
    VERSION 1.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
)

add_library(memscope STATIC
    src/memscope.c
)

target_include_directories(memscope
    PUBLIC ${PROJECT_SOURCE_DIR}/include
)

add_executable(memscope_demo
    examples/demo.c
)

target_link_libraries(memscope_demo PRIVATE memscope)

enable_testing()

add_executable(memscope_test
    tests/test_memscope.c
)

target_link_libraries(memscope_test PRIVATE memscope)

add_test(NAME MemScopeTests COMMAND memscope_test)
