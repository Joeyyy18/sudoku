add_executable(sudoku main.cpp)

target_link_libraries(sudoku PRIVATE engine raylib board)