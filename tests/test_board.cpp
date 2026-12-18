// tests/test_board.cpp
#include <cassert>
#include <iostream>
#include <stdexcept>
#include "board.hpp"
#include "cell.hpp"

int main() {
    Board board("boards/board_1.txt");

    assert(board.get_size() == 9);
    assert(board.get_name() == "1");
    assert(board.get_cell(0, 0).get_value() == 5);
    assert(board.get_cell(0, 1).get_value() == 0);
    assert(board.get_cell(8, 8).get_value() == 2);

    assert(board.get_cell(0, 0).is_default() == true);   // clue
    assert(board.get_cell(0, 1).is_default() == false);  // empty

    // set_cell on a clue: no-op
    board.set_cell(0, 0, 9);
    assert(board.get_cell(0, 0).get_value() == 5);

    // set_cell on an empty cell: writes
    board.set_cell(0, 1, 7);
    assert(board.get_cell(0, 1).get_value() == 7);

    // set_cell with an invalid value: throws
    bool threw = false;
    try { board.set_cell(0, 1, 10); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    // out-of-bounds get_cell: throws
    threw = false;
    try { board.get_cell(9, 0); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    // Cell basics
    Cell c(5, true);
    assert(c.get_value() == 5);
    assert(c.is_default() == true);
    c.set_value(7);
    assert(c.get_value() == 7);

    assert(is_value_ok(0));
    assert(is_value_ok(9));
    assert(!is_value_ok(10));
    assert(!is_value_ok(-1));

    std::cout << "All Board/Cell tests passed\n";
    return 0;
}