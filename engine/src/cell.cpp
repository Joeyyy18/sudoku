#include "cell.hpp"

Cell::Cell(int value, bool is_default) {
    if (is_value_ok(value)) {
        value_ = value;
        defaultness_ = is_default;
    }
}

bool Cell::is_default() const {
    return defaultness_;
}

int Cell::get_value() const {
    return value_;
}

void Cell::set_value(int value) {
    if (is_value_ok(value)) {
        value_ = value;
    }
}

bool is_value_ok(int value) {
    return (value < 0 || value > 9) ? false : true;
}