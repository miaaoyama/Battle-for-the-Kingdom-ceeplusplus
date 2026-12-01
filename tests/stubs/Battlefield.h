#ifndef TEST_STUB_BATTLEFIELD_H
#define TEST_STUB_BATTLEFIELD_H

#include "Character.h"
#include "Position.h"
#include <stdexcept>

class Battlefield {
private:
    bool movementAllowed = true;
    int movementCalls = 0;

public:
    void initialize() {
        movementAllowed = true;
        movementCalls = 0;
    }

    bool canMove(
        const Character&,
        const Position&
    ) const {
        return movementAllowed;
    }

    void moveCharacter(
        Character& character,
        const Position& destination
    ) {
        if (!canMove(character, destination)) {
            throw std::runtime_error("Invalid movement.");
        }

        ++movementCalls;
    }

    void setMovementAllowed(bool allowed) {
        movementAllowed = allowed;
    }

    int getMovementCalls() const {
        return movementCalls;
    }
};

#endif
