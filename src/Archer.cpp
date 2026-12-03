#include "Archer.h"
#include "Battlefield.h"
#include "Exceptions.h"
#include <algorithm>

/*
 * ============================================================================
 * Implements Archer stats initialization, Power Shot target/range/LoS
 * validation and execution, and turn-end cooldown decrementing.
 * ============================================================================
 */

 // ============================================================================
 // Constructors & Destructor
 // ============================================================================

Archer::Archer(int ownerId, const Position& position)
    : Character("Archer",
        ownerId,
        ARCHER_HEALTH,
        ARCHER_ATTACK,
        ARCHER_MOVEMENT,
        ARCHER_ATTACK_RANGE,
        position),
    powerShotCooldown(0) {
}

// ============================================================================
// Getters
// ============================================================================

int Archer::getPowerShotCooldown() const {
    return powerShotCooldown;
}

bool Archer::isPowerShotReady() const {
    return powerShotCooldown == 0;
}

std::string Archer::getType() const {
    return "Archer";
}

// ============================================================================
// Setters
// ============================================================================

void Archer::setPowerShotCooldown(int cooldown) {
    powerShotCooldown = std::max(0, cooldown);
}

// ============================================================================
// Polymorphic & Turn Overrides
// ============================================================================

void Archer::useSpecialAbility(Battlefield& battlefield, Character* target) {
    // 1. Validate Archer state, target pointer, and cooldown
    if (!isAlive()) {
        throw InvalidActionException("Defeated Archer cannot use Power Shot.");
    }
    if (target == nullptr) {
        throw InvalidActionException("Power Shot requires a valid target.");
    }
    if (!target->isAlive()) {
        throw InvalidActionException("Cannot target a defeated character.");
    }
    if (powerShotCooldown > 0) {
        throw InvalidActionException("Power Shot is still on cooldown.");
    }

    // 2. Validate enemy allegiance, Manhattan range, and line of sight
    if (target->getOwnerId() == ownerId) {
        throw InvalidActionException("Power Shot cannot target an allied unit.");
    }
    if (position.distanceTo(target->getPosition()) > attackRange) {
        throw InvalidActionException("Target is out of Power Shot range.");
    }
    if (!battlefield.hasLineOfSight(position, target->getPosition())) {
        throw InvalidActionException("No line of sight to target.");
    }

    // 3. Apply Power Shot damage and start cooldown
    target->takeDamage(POWER_SHOT_DAMAGE);
    powerShotCooldown = POWER_SHOT_COOLDOWN_CYCLES;
}

void Archer::endTurn() {
    Character::endTurn();
    if (powerShotCooldown > 0) {
        --powerShotCooldown;
    }
}