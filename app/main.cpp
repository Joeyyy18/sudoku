#include "board.hpp"
#include <raylib.h>
#include <iostream>

constexpr int CELL_COUNT = 9;
constexpr double WINDOW_PADDING = .05;
constexpr double MARGIN_BOARD_PANEL = .05;
constexpr double CELL_PADDING = .1;

void draw_board_terminal(const Board &board);
void draw_grid(double grid_length, double cell_ratio, double usable_width_space, double usable_height_space);
void draw_digits(const Board &board, double grid_length, double cell_ratio);
void draw_board(const Board &board);

int main(void) {

    Board board("boards/board_1.txt");
    
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(900, 600, "Sudoku by Joey");
    SetTargetFPS(60);

    draw_board_terminal(board); // to compare window output with terminal output (source of truth)

    while(!WindowShouldClose()) {
        // Input section
        // ...

        // Drawing section
        BeginDrawing();

        ClearBackground(BLACK);
        draw_board(board);
        
        EndDrawing();
    }

    CloseWindow();

    return 0;
}

void draw_board_terminal(const Board &board) {
    std::cout << "Board_name : " << board.get_name() << std::endl;
    for (size_t row = 0; row < board.get_size(); row++) {
        for (size_t column = 0; column < board.get_size(); column++) {
            std::cout << '|' << std::to_string(board.get_cell(row, column).get_value());
        }
        std::cout << '|' << std::endl;
    }
}

void draw_grid(double grid_length, double cell_ratio, double usable_width_space, double usable_height_space) {
    double initial_width_offset = GetScreenWidth() * WINDOW_PADDING;
    double initial_height_offset = GetScreenHeight() * WINDOW_PADDING;
    double width_slack = usable_width_space - grid_length;
    double height_slack = usable_height_space - grid_length;
    double current_column_x = initial_width_offset + width_slack / 2;
    double current_column_y = initial_height_offset + height_slack / 2;
    double current_line_x = initial_width_offset + width_slack / 2; 
    double current_line_y = initial_height_offset + height_slack / 2;

    for (size_t i = 0; i < CELL_COUNT + 1; i++) {
        DrawLine(current_column_x, current_column_y, current_column_x, grid_length + initial_height_offset + height_slack / 2, LIGHTGRAY);
        current_column_x += cell_ratio;
        DrawLine(current_line_x, current_line_y, grid_length + initial_width_offset + width_slack / 2, current_line_y, LIGHTGRAY);
        current_line_y += cell_ratio;
    }
}

// TODO : adjust digit position relative to the board, offset and slack, and adjust digit padding relative to cell_ratio (and MeasureText)
void draw_digits(const Board &board, double grid_length, double cell_ratio) {
    double digit_y = GetScreenHeight() * WINDOW_PADDING + cell_ratio * CELL_PADDING;
    for (size_t row = 0; row < CELL_COUNT; row++) {
        double digit_x = GetScreenHeight() * WINDOW_PADDING + cell_ratio * CELL_PADDING;
        for (size_t column = 0; column < CELL_COUNT; column++) {
            std::string digit = std::to_string(board.get_cell(row, column).get_value());
            // we can assume that if the board has been created all value are 0 <= value <= 9
            if (digit != "0") {
                DrawText(digit.c_str(), digit_x, digit_y, 30, LIGHTGRAY);
            }
            digit_x += cell_ratio;
        }
        digit_y += cell_ratio;
    }
}

void draw_board(const Board &board) {
    double usable_width_space = GetScreenWidth() * (1 - (2 * WINDOW_PADDING + MARGIN_BOARD_PANEL)) * .75;
    double usable_height_space = GetScreenHeight() * (1 - 2 * WINDOW_PADDING);
    double grid_length = std::min(usable_width_space, usable_height_space);
    double cell_ratio = grid_length / CELL_COUNT;
    draw_grid(grid_length, cell_ratio, usable_width_space, usable_height_space);
    //draw_digits(board, grid_length, cell_ratio);
}