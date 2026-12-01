#ifndef TEST_STUB_CHARACTER_H
#define TEST_STUB_CHARACTER_H

#include "Inventory.h"
#include "Position.h"
#include <stdexcept>
#include <string>

class Character {
private:
    Inventory inventory;
    Position position{0, 0};
    int ownerId;
    bool alive;
    int beginTurnCalls = 0;
    int endTurnCalls = 0;
    int defendCalls = 0;
    int specialAbilityCalls = 0;
    bool abilityAllowed = true;
    bool eliminateAbilityTarget = false;

public:
    explicit Character(int ownerId = 1)
        : ownerId(ownerId), alive(true) {}

    virtual ~Character() = default;

    Position getPosition() const {
        return position;
    }

    void setPosition(const Position& value) {
        position = value;
    }

    Inventory& getInventory() {
        return inventory;
    }

    const Inventory& getInventory() const {
        return inventory;
    }

    virtual std::string getType() const {
        return "Character";
    }

    virtual int getOwnerId() const {
        return ownerId;
    }

    virtual bool isAlive() const {
        return alive;
    }

    virtual void beginTurn() { ++beginTurnCalls; }
    virtual void endTurn() { ++endTurnCalls; }
    int getBeginTurnCalls() const { return beginTurnCalls; }
    int getEndTurnCalls() const { return endTurnCalls; }

    virtual void defend() {
        ++defendCalls;
    }
    int getDefendCalls() const {
        return defendCalls;
    }

    virtual void useSpecialAbility(
        class Battlefield&,
        Character* target
    ) {
        if (!abilityAllowed) {
            throw std::runtime_error("Ability rejected.");
        }

        ++specialAbilityCalls;

        if (eliminateAbilityTarget && target != nullptr) {
            target->eliminate();
        }
    }

    int getSpecialAbilityCalls() const {
        return specialAbilityCalls;
    }

    void setAbilityAllowed(bool allowed) {
        abilityAllowed = allowed;
    }

    void setEliminateAbilityTarget(bool value) {
        eliminateAbilityTarget = value;
    }

    void eliminate() {
        alive = false;
    }
};

#endif
