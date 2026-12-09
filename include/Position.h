#ifndef POSITION_H
#define POSITION_H

#include <ostream>

// A spot on the board (row, column).
class Position {
public:
    Position(int row, int column);

    int getRow() const;
    int getColumn() const;

    // How many squares apart, counting up/down/left/right only.
    int distanceTo(const Position& other) const;

    // Same row or same column.
    bool isInStraightLineWith(const Position& other) const;

    bool operator==(const Position& other) const;
    bool operator!=(const Position& other) const;

private:
    int row;
    int column;
};

// Prints it as (row, column).
std::ostream& operator<<(std::ostream& out, const Position& position);

#endif
