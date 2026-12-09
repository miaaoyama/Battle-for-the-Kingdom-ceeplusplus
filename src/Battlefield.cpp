#include "Battlefield.h"
#include "Character.h"
#include "Exceptions.h"

#include <cctype>
#include <queue>

Battlefield::Battlefield() {
    initialize();
}

void Battlefield::initialize() {
    for (int row = 0; row < SIZE; ++row) {
        for (int column = 0; column < SIZE; ++column) {
            occupants[row][column] = nullptr;
            obstacles[row][column] = false;
        }
    }

    addObstacle(Position(2, 3));
    addObstacle(Position(4, 4));
}

bool Battlefield::isValidPosition(const Position& position) const {
    return position.getRow() >= 0 && position.getRow() < SIZE &&
           position.getColumn() >= 0 && position.getColumn() < SIZE;
}

bool Battlefield::isOccupied(const Position& position) const {
    return getCharacterAt(position) != nullptr;
}

bool Battlefield::isObstacle(const Position& position) const {
    if (!isValidPosition(position)) {
        return false;
    }
    return obstacles[position.getRow()][position.getColumn()];
}

Character* Battlefield::getCharacterAt(const Position& position) {
    if (!isValidPosition(position)) {
        return nullptr;
    }
    return occupants[position.getRow()][position.getColumn()];
}

const Character* Battlefield::getCharacterAt(const Position& position) const {
    if (!isValidPosition(position)) {
        return nullptr;
    }
    return occupants[position.getRow()][position.getColumn()];
}

void Battlefield::placeCharacter(Character& character) {
    const Position position = character.getPosition();

    if (!isValidPosition(position)) {
        throw InvalidMoveException("Cannot place a character off the board.");
    }
    if (isObstacle(position)) {
        throw InvalidMoveException("Cannot place a character on an obstacle.");
    }
    if (isOccupied(position)) {
        throw InvalidMoveException("That square is already occupied.");
    }

    occupants[position.getRow()][position.getColumn()] = &character;
}

void Battlefield::removeCharacter(Character& character) {
    // Scan the whole board in case the character's position is out of date.
    for (auto& row : occupants) {
        for (Character*& square : row) {
            if (square == &character) {
                square = nullptr;
            }
        }
    }
}

bool Battlefield::canMove(const Character& character,
                          const Position& destination) const {
    const Position start = character.getPosition();

    if (!character.isAlive() || getCharacterAt(start) != &character) {
        return false;
    }

    // Not moving is allowed.
    if (destination == start) {
        return true;
    }

    if (!isValidPosition(destination) || isObstacle(destination) ||
        isOccupied(destination)) {
        return false;
    }

    // Too far even in the best case, no need to search.
    const int maxSteps = character.getMovementRange();
    if (start.distanceTo(destination) > maxSteps) {
        return false;
    }

    // BFS out from the start, one step at a time, until we hit the
    // destination or run out of steps. Obstacles and characters block.
    std::array<std::array<bool, SIZE>, SIZE> visited{};
    std::queue<std::pair<Position, int>> toVisit; // square + steps taken

    visited[start.getRow()][start.getColumn()] = true;
    toVisit.push({start, 0});

    const int rowSteps[4] = {-1, 1, 0, 0};
    const int columnSteps[4] = {0, 0, -1, 1};

    while (!toVisit.empty()) {
        const Position current = toVisit.front().first;
        const int steps = toVisit.front().second;
        toVisit.pop();

        if (current == destination) {
            return true;
        }
        if (steps == maxSteps) {
            continue;
        }

        for (int i = 0; i < 4; ++i) {
            const Position next(current.getRow() + rowSteps[i],
                                current.getColumn() + columnSteps[i]);

            if (!isValidPosition(next) || isObstacle(next) ||
                isOccupied(next) ||
                visited[next.getRow()][next.getColumn()]) {
                continue;
            }

            visited[next.getRow()][next.getColumn()] = true;
            toVisit.push({next, steps + 1});
        }
    }

    return false;
}

void Battlefield::moveCharacter(Character& character,
                                const Position& destination) {
    if (!canMove(character, destination)) {
        throw InvalidMoveException("Cannot move " + character.getName() +
                                   " to that square.");
    }

    const Position start = character.getPosition();
    occupants[start.getRow()][start.getColumn()] = nullptr;
    occupants[destination.getRow()][destination.getColumn()] = &character;
    character.setPosition(destination);
}

bool Battlefield::hasLineOfSight(const Position& start,
                                 const Position& end) const {
    if (!isValidPosition(start) || !isValidPosition(end)) {
        return false;
    }
    if (start == end) {
        return true;
    }
    if (!start.isInStraightLineWith(end)) {
        return false;
    }

    // Which way to step: -1, 0 or 1 for row and column.
    const int rowStep = (end.getRow() > start.getRow()) -
                        (end.getRow() < start.getRow());
    const int columnStep = (end.getColumn() > start.getColumn()) -
                           (end.getColumn() < start.getColumn());

    // Only check the squares in between, not start or end.
    Position current(start.getRow() + rowStep, start.getColumn() + columnStep);
    while (current != end) {
        if (isObstacle(current) || isOccupied(current)) {
            return false;
        }
        current = Position(current.getRow() + rowStep,
                           current.getColumn() + columnStep);
    }

    return true;
}

void Battlefield::addObstacle(const Position& position) {
    obstacles[position.getRow()][position.getColumn()] = true;
}

std::ostream& operator<<(std::ostream& out, const Battlefield& battlefield) {
    out << "  ";
    for (int column = 0; column < Battlefield::SIZE; ++column) {
        out << column << ' ';
    }
    out << '\n';

    for (int row = 0; row < Battlefield::SIZE; ++row) {
        out << row << ' ';
        for (int column = 0; column < Battlefield::SIZE; ++column) {
            const Position square(row, column);
            const Character* character = battlefield.getCharacterAt(square);

            char symbol = '.';
            if (battlefield.isObstacle(square)) {
                symbol = 'X';
            } else if (character != nullptr) {
                // First letter of the type, lowercase for player 2.
                symbol = character->getType().empty() ? '?'
                                                      : character->getType()[0];
                if (character->getOwnerId() == 2) {
                    symbol = static_cast<char>(
                        std::tolower(static_cast<unsigned char>(symbol)));
                }
            }
            out << symbol << ' ';
        }
        out << '\n';
    }
    return out;
}
