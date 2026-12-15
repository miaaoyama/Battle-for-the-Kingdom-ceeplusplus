#include "HealthPotion.h"
#include "Character.h"
#include "Exceptions.h"

std::string HealthPotion::getName() const {
    return "Health Potion";
}

void HealthPotion::use(Character& target) {
    if (!target.isAlive()) {
        throw InvalidActionException(
            "Cannot use a potion on an eliminated character."
        );
    }

    if (target.getHealth() >= target.getMaxHealth()) {
        throw InvalidActionException(
            "Cannot use a potion at maximum health."
        );
    }

    target.heal(HEAL_AMOUNT);
}
