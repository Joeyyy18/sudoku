#include <raylib.h>
#include "engine.hpp"

int main(void) {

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