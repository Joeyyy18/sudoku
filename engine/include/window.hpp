#ifndef WINDOW_H
#define WINDOW_H

#include "board.hpp"

constexpr int CELL_COUNT = 9;
constexpr double WINDOW_PADDING = .05;
constexpr double MARGIN_BOARD_PANEL = .05;
constexpr double CELL_PADDING = .1;
constexpr int DIGIT_SIZE = 40;

struct WindowLayout {

    // window specific
    double usable_width_space;
    double usable_height_space;

    // grid specific
    double grid_length;
    double cell_ratio;
    double grid_initial_width_offset;
    double grid_initial_height_offset;
    double grid_width_slack;
    double grid_height_slack;
    double grid_origin_x;
    double grid_origin_y;
};


void draw_grid(const WindowLayout &wl);

void draw_digits(const Board &board, const WindowLayout &wl);

void draw_board(const Board &board, const WindowLayout &wl);

void compute_layout(WindowLayout &wl);

// debug helper
void draw_board_terminal(const Board &board);

#endif