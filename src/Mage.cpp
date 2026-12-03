#include "Mage.h"
#include "Battlefield.h"
#include "Exceptions.h"
#include <algorithm>

/*
 * ============================================================================
 * Implements Mage stats initialization and targeted allied Heal validation
 * (target non-null, alive, friendly, injured, in range, and in LoS).
 * ============================================================================
 */

 // ============================================================================
 // Constructors & Destructor
 // ============================================================================

Mage::Mage(int ownerId, const Position& position)
    : Character("Mage",
        ownerId,
        MAGE_HEALTH,
        MAGE_ATTACK,
        MAGE_MOVEMENT,
        MAGE_ATTACK_RANGE,
        position),
    healsRemaining(INITIAL_HEALS) {
}

// ============================================================================
// Getters
// ============================================================================

int Mage::getHealsRemaining() const {
    return healsRemaining;
}

std::string Mage::getType() const {
    return "Mage";
}

// ============================================================================
// Setters
// ============================================================================

void Mage::setHealsRemaining(int heals) {
    healsRemaining = std::max(0, heals);
}

// ============================================================================
// Polymorphic Overrides
// ============================================================================

void Mage::useSpecialAbility(Battlefield& battlefield, Character* target) {
    // 1. Validate Mage state, target pointer, and remaining charges
    if (!isAlive()) {
        throw InvalidActionException("Defeated Mage cannot cast Heal.");
    }
    if (target == nullptr) {
        throw InvalidActionException("Mage Heal requires a valid target.");
    }
    if (!target->isAlive()) {
        throw InvalidActionException("Cannot heal a defeated character.");
    }
    if (healsRemaining <= 0) {
        throw InvalidActionException("Mage has no heals remaining.");
    }

    // 2. Validate friendly allegiance, injured status, range, and line of sight
    if (target->getOwnerId() != ownerId) {
        throw InvalidActionException("Mage can only heal allied characters.");
    }
    if (target->getHealth() >= target->getMaxHealth()) {
        throw InvalidActionException("Target is already at maximum health.");
    }
    if (position.distanceTo(target->getPosition()) > attackRange) {
        throw InvalidActionException("Target is out of Mage healing range.");
    }
    if (target != this && !battlefield.hasLineOfSight(position, target->getPosition())) {
        throw InvalidActionException("No line of sight to heal target.");
    }

    // 3. Apply healing and consume one charge
    target->heal(HEAL_AMOUNT);
    --healsRemaining;
}