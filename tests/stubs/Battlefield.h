#ifndef TEST_STUB_BATTLEFIELD_H
#define TEST_STUB_BATTLEFIELD_H

#include "Character.h"
#include "Position.h"
#include <stdexcept>

class Battlefield {
private:
    bool movementAllowed = true;
    int removalCalls = 0;
    int movementCalls = 0;
    int placementCalls = 0;

public:
    void initialize() {
        movementAllowed = true;
        movementCalls = 0;
        removalCalls = 0;
        placementCalls = 0;
    }

    void placeCharacter(Character&) {
        ++placementCalls;
    }

    int getPlacementCalls() const {
        return placementCalls;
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

    void removeCharacter(Character&) {
        ++removalCalls;
    }

    int getRemovalCalls() const {
        return removalCalls;
    }

    int getMovementCalls() const {
        return movementCalls;
    }
};

#endif
