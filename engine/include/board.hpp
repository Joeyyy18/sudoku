#ifndef BOARD_H
#define BOARD_H

#include "cell.hpp"
#include <array>
#include <string>

class Board {
private:
    std::string name_;
    std::array<std::array<Cell, 9>, 9> board_;

public:
    Board(const std::string &path_to_source_file);

    // getters
    size_t get_size() const;

    const std::string &get_name() const;

    Cell &get_cell(int row, int column);

    const Cell &get_cell(int row, int column) const;

    // setters
    void set_cell(int row, int column, int value);    
};

#endif