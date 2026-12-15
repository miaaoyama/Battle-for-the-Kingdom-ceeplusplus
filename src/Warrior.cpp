#include "Warrior.h"
#include "Battlefield.h"
#include "Exceptions.h"

/*
 * ============================================================================
 * Implements Warrior stats initialization, Shield activation (accepting
 * nullptr or self), Shield damage mitigation & expiration on hit, and
 * turn-start Shield reset.
 * ============================================================================
 */

 // ============================================================================
 // Constructors & Destructor
 // ============================================================================

Warrior::Warrior(int ownerId, const Position& position)
    : Character("Warrior",
        ownerId,
        WARRIOR_HEALTH,
        WARRIOR_ATTACK,
        WARRIOR_MOVEMENT,
        WARRIOR_ATTACK_RANGE,
        position),
    shieldActive(false) {
}

// ============================================================================
// Getters
// ============================================================================

bool Warrior::isShieldActive() const {
    return shieldActive;
}

std::string Warrior::getType() const {
    return "Warrior";
}

// ============================================================================
// Setters
// ============================================================================

void Warrior::setShieldActive(bool active) {
    shieldActive = active;
}

// ============================================================================
// Polymorphic & Combat Overrides
// ============================================================================

void Warrior::useSpecialAbility(Battlefield& battlefield, Character* target) {
    (void)battlefield; // Battlefield grid check not needed for self-shield

    if (!isAlive()) {
        throw InvalidActionException("Defeated Warrior cannot activate Shield.");
    }
    // Contract allows target == nullptr (or self) for Warrior Shield
    if (target != nullptr && target != this) {
        throw InvalidActionException("Warrior Shield cannot target another unit.");
    }
    if (shieldActive) {
        throw InvalidActionException("Warrior Shield is already active.");
    }
    if (isDefending()) {
        throw InvalidActionException("Cannot activate Warrior Shield while Defending.");
    }

    shieldActive = true;
}

void Warrior::takeDamage(int damage) {
    if (damage <= 0 || !isAlive()) {
        return;
    }

    int mitigatedDamage = damage;
    if (shieldActive) {
        mitigatedDamage = damage / 2;
        // Shield expires immediately after receiving a successful enemy attack
        shieldActive = false;
    }

    Character::takeDamage(mitigatedDamage);
}

void Warrior::beginTurn() {
    Character::beginTurn();
    // Shield expires at the start of this Warrior's next selected turn
    shieldActive = false;
}
void Warrior::defend() {
    if (shieldActive) {
        throw InvalidActionException("Cannot Defend while Warrior Shield is active.");
    }
    Character::defend();
}