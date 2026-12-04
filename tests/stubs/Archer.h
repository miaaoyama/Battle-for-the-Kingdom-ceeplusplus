#ifndef TEST_STUB_ARCHER_H
#define TEST_STUB_ARCHER_H

#include "Character.h"

class Archer : public Character {
public:
    Archer(int ownerId, const Position& position)
        : Character(ownerId) {
        setPosition(position);
    }

    std::string getType() const override {
        return "Archer";
    }
};

#endif
