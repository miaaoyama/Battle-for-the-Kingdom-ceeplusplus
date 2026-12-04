#ifndef TEST_STUB_POSITION_H
#define TEST_STUB_POSITION_H

class Position {
private:
    int row;
    int column;

public:
    Position(int row, int column)
        : row(row), column(column) {}

    int getRow() const { return row; }
    int getColumn() const { return column; }
};

#endif
