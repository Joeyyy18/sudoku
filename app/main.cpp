#include "board.hpp"
#include "window.hpp"
#include <raylib.h>

int main(void) {

    Board board("boards/board_1.txt");

    WindowLayout wl;
    
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(900, 600, "Sudoku by Joey");
    SetTargetFPS(60);

    //draw_board_terminal(board); // to compare window output with terminal output (source of truth)

    while(!WindowShouldClose()) {
        // Input section
        // ...

        // Drawing section
        BeginDrawing();

        ClearBackground(BLACK);
        compute_layout(wl);
        draw_board(board, wl);
        
        EndDrawing();
    }

    CloseWindow();

    return 0;
}