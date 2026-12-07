# /CMakeLists.txt
cmake_minimum_required(VERSION 3.10)
project(allocatorlib C)

add_executable(allocatorlib
  test.c
  src/arena.c
  src/pool.c
  src/slab.c
  src/bump.c
)

target_include_directories(allocatorlib PRIVATE include)
target_compile_options(allocatorlib PRIVATE)