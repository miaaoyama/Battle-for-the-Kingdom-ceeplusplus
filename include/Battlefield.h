#ifndef BATTLEFIELD_H
#define BATTLEFIELD_H

#include "Position.h"

#include <array>
#include <ostream>

class Character;

// The 8x8 board. Tracks obstacles and who's standing where.
// Player owns the characters, the board just points to them.
class Battlefield {
public:
    static constexpr int SIZE = 8;

    Battlefield();

    // Wipes the board and puts the obstacles back at (2,3) and (4,4).
    void initialize();

    bool isValidPosition(const Position& position) const;
    bool isOccupied(const Position& position) const;
    bool isObstacle(const Position& position) const;

    // Returns nullptr if the square is empty or off the board.
    Character* getCharacterAt(const Position& position);
    const Character* getCharacterAt(const Position& position) const;

    // Puts the character on the board at its current position.
    void placeCharacter(Character& character);

    bool canMove(const Character& character,
                 const Position& destination) const;

    // Throws InvalidMoveException if the move isn't allowed.
    void moveCharacter(Character& character, const Position& destination);

    // Straight line with nothing in between. Diagonals don't count.
    bool hasLineOfSight(const Position& start, const Position& end) const;

    void removeCharacter(Character& character);

private:
    void addObstacle(const Position& position);

    std::array<std::array<Character*, SIZE>, SIZE> occupants;
    std::array<std::array<bool, SIZE>, SIZE> obstacles;
};

// Prints the board. W/A/M = player 1, w/a/m = player 2, X = obstacle.
std::ostream& operator<<(std::ostream& out, const Battlefield& battlefield);

#endif
