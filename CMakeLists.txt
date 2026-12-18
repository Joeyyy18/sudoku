cmake_minimum_required(VERSION 3.20) # standard
project(sudoku CXX)

find_package(raylib REQUIRED)

add_subdirectory(engine)
add_subdirectory(tests)
add_subdirectory(app)

enable_testing()