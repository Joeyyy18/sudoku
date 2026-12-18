#include "engine.hpp"
#include "board.hpp"
#include <raylib.h>
#include <iostream>

int main(void) {

    try {
        Board board("boards/board_1.txt");
    std::cout << "Board : " << board.get_name() << std::endl;
    for (size_t row = 0; row < board.get_size(); row++) {
        for (size_t column = 0; column < board.get_size(); column++) {
            std::cout << '|' << std::to_string(board.get_cell(row, column).get_value());
        }
        std::cout << '|' << std::endl;
    }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    print_status();
    
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 800, "Sudoku");
    SetTargetFPS(60);

    while(!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("The first window !", 200, 400, 40, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}