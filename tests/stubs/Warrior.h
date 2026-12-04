#ifndef TEST_STUB_WARRIOR_H
#define TEST_STUB_WARRIOR_H

#include "Character.h"

class Warrior : public Character {
public:
    Warrior(int ownerId, const Position& position)
        : Character(ownerId) {
        setPosition(position);
    }

    std::string getType() const override {
        return "Warrior";
    }
};

#endif
