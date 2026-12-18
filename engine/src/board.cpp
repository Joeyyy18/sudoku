#include "board.hpp"
#include <fstream>
#include <stdexcept>

Board::Board(const std::string &path_to_source_file) {
    if (path_to_source_file.empty()) {
        throw std::invalid_argument("Path to source file cannot be empty.");
    }

    std::ifstream source_file(path_to_source_file);
    if (!source_file) {
        throw std::runtime_error("Source file " + path_to_source_file + " couldn't be opened.");
    }

    std::string current_line;
    if (!std::getline(source_file, current_line)) {
        throw std::runtime_error("Couldn't parse the name of the board from " + path_to_source_file);
    }
    name_ = current_line;

    for (size_t row = 0; row < get_size(); row++) {
        if (!std::getline(source_file, current_line)) {
            throw std::runtime_error("Error while reading from " + path_to_source_file);
        }
        
        for (size_t column = 0; column < get_size(); column++) {
            if (current_line.size() < 9) {
                throw std::runtime_error("Board line too short : " + current_line + '.');
            }
            char c = current_line.at(column);
            if (c < '0' || c > '9') {
                throw std::runtime_error("Non-digit in board file : " + current_line + '.');
            }
            int digit = c - '0';
            board_[row][column] = Cell(digit, digit != 0);
        }
    }
}

size_t Board::get_size() const {
    return board_.size();
}

const std::string &Board::get_name() const {
    return name_;
}

Cell &Board::get_cell(int row, int column) {
    if (row < 0 || row >= get_size() || column < 0 || column >= get_size()) {
        throw std::invalid_argument("Indexes must range from 0 to " + std::to_string(get_size() - 1));
    }
    return board_[row][column];
}

const Cell &Board::get_cell(int row, int column) const {
    if (row < 0 || row >= get_size() || column < 0 || column >= get_size()) {
        throw std::invalid_argument("Indexes must range from 0 to " + std::to_string(get_size() - 1));
    }
    return board_[row][column];
}

void Board::set_cell(int row, int column, int value) {
    if (!get_cell(row, column).is_default()) {
        if (!is_value_ok(value)) {
            throw std::invalid_argument("Cell value must be between 1 and 9 or empty (0), currant value was: " + std::to_string(value) + '.');
        }
        get_cell(row, column).set_value(value);
    }
}