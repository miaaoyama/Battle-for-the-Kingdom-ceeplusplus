#ifndef TEST_STUB_MAGE_H
#define TEST_STUB_MAGE_H

#include "Character.h"

class Mage : public Character {
public:
    Mage(int ownerId, const Position& position)
        : Character(ownerId) {
        setPosition(position);
    }

    std::string getType() const override {
        return "Mage";
    }
};

#endif
