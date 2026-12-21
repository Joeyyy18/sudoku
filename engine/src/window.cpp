#include "window.hpp"
#include <iostream>
#include <raylib.h>

void draw_board_terminal(const Board &board) {
    std::cout << "Board_name : " << board.get_name() << std::endl;
    for (size_t row = 0; row < board.get_size(); row++) {
        for (size_t column = 0; column < board.get_size(); column++) {
            std::cout << '|' << std::to_string(board.get_cell(row, column).get_value());
        }
        std::cout << '|' << std::endl;
    }
}

void draw_grid(const WindowLayout &wl) {
    double current_column_x = wl.grid_origin_x;
    double current_column_y = wl.grid_origin_y;
    double current_line_x = wl.grid_origin_x; 
    double current_line_y = wl.grid_origin_y;

    for (size_t i = 0; i < CELL_COUNT + 1; i++) {
        DrawLine(current_column_x, current_column_y, current_column_x, wl.grid_length + wl.grid_origin_y, LIGHTGRAY);
        current_column_x += wl.cell_ratio;
        DrawLine(current_line_x, current_line_y, wl.grid_length + wl.grid_origin_x, current_line_y, LIGHTGRAY);
        current_line_y += wl.cell_ratio;
    }
}

void draw_digits(const Board &board,const  WindowLayout &wl) {
    double digit_y = wl.grid_origin_y + wl.cell_ratio / 5;
    for (size_t row = 0; row < CELL_COUNT; row++) {
        double digit_x = wl.grid_origin_x + wl.cell_ratio / 3;
        for (size_t column = 0; column < CELL_COUNT; column++) {
            std::string digit = std::to_string(board.get_cell(row, column).get_value());
            // we can assume that if the board has been created all value are 0 <= value <= 9
            if (digit != "0") {
                DrawText(digit.c_str(), digit_x, digit_y, DIGIT_SIZE, LIGHTGRAY);
            }
            digit_x += wl.cell_ratio;
        }
        digit_y += wl.cell_ratio;
    }
}

void draw_board(const Board &board, const WindowLayout &wl) { 
    draw_grid(wl);
    draw_digits(board, wl);
}

void compute_layout(WindowLayout &wl) {
    wl.usable_width_space = GetScreenWidth() * (1 - (2 * WINDOW_PADDING + MARGIN_BOARD_PANEL)) * .75;
    wl.usable_height_space = GetScreenHeight() * (1 - 2 * WINDOW_PADDING);
    wl.grid_length = std::min(wl.usable_width_space, wl.usable_height_space);
    wl.cell_ratio = wl.grid_length / CELL_COUNT;
    wl.grid_initial_width_offset = GetScreenWidth() * WINDOW_PADDING;
    wl.grid_initial_height_offset = GetScreenHeight() * WINDOW_PADDING;
    wl.grid_width_slack = wl.usable_width_space - wl.grid_length;
    wl.grid_height_slack = wl.usable_height_space - wl.grid_length;
    wl.grid_origin_x = wl.grid_initial_width_offset + wl.grid_width_slack / 2;
    wl.grid_origin_y = wl.grid_initial_height_offset + wl.grid_height_slack / 2;
}