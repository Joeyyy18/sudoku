#ifndef CELL_H
#define CELL_H

struct Cell {
    int value_ = 0;
    bool defaultness_ = false;

    Cell() = default;
    Cell(int value, bool is_default);

    bool is_default() const;

    int get_value() const;

    void set_value(int value);
};

bool is_value_ok(int value);

#endif