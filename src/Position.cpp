#include "Position.h"

#include <cstdlib>

Position::Position(int row, int column)
    : row(row), column(column) {
}

int Position::getRow() const {
    return row;
}

int Position::getColumn() const {
    return column;
}

int Position::distanceTo(const Position& other) const {
    return std::abs(row - other.row) + std::abs(column - other.column);
}

bool Position::isInStraightLineWith(const Position& other) const {
    return row == other.row || column == other.column;
}

bool Position::operator==(const Position& other) const {
    return row == other.row && column == other.column;
}

bool Position::operator!=(const Position& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& out, const Position& position) {
    out << "(" << position.getRow() << ", " << position.getColumn() << ")";
    return out;
}
