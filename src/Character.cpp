#include "Character.h"
#include "Exceptions.h"
#include <algorithm>

/* ============================================================================
 * Implements base Character construction, getters/setters, damage calculation
 * with Defend consumption on hit, healing validation, and turn hooks.
 * ============================================================================
 */

 // ============================================================================
 // Constructors & Destructor
 // ============================================================================

Character::Character(const std::string& name,
    int ownerId,
    int maxHealth,
    int attackStrength,
    int movementRange,
    int attackRange,
    const Position& position)
    : name(name),
    ownerId(ownerId),
    health(std::max(1, maxHealth)),
    maxHealth(std::max(1, maxHealth)),
    attackStrength(std::max(0, attackStrength)),
    movementRange(std::max(0, movementRange)),
    attackRange(std::max(1, attackRange)),
    position(position),
    inventory(),
    defending(false) {
}

// ============================================================================
// Getters
// ============================================================================

const std::string& Character::getName() const {
    return name;
}

int Character::getOwnerId() const {
    return ownerId;
}

int Character::getHealth() const {
    return health;
}

int Character::getMaxHealth() const {
    return maxHealth;
}

int Character::getAttackStrength() const {
    return attackStrength;
}

int Character::getMovementRange() const {
    return movementRange;
}

int Character::getAttackRange() const {
    return attackRange;
}

bool Character::isAlive() const {
    return health > 0;
}

bool Character::isDefending() const {
    return defending;
}

Position Character::getPosition() const {
    return position;
}

Inventory& Character::getInventory() {
    return inventory;
}

const Inventory& Character::getInventory() const {
    return inventory;
}

// ============================================================================
// Setters
// ============================================================================

void Character::setPosition(const Position& position) {
    this->position = position;
}

void Character::setHealth(int newHealth) {
    health = std::clamp(newHealth, 0, maxHealth);
}

void Character::setAttackStrength(int newAttackStrength) {
    attackStrength = std::max(0, newAttackStrength);
}

void Character::setMovementRange(int newMovementRange) {
    movementRange = std::max(0, newMovementRange);
}

void Character::setAttackRange(int newAttackRange) {
    attackRange = std::max(1, newAttackRange);
}

void Character::setDefending(bool isDefending) {
    defending = isDefending;
}

// ============================================================================
// Core Combat & Turn Lifecycle
// ============================================================================

void Character::takeDamage(int damage) {
    if (damage <= 0 || !isAlive()) {
        return;
    }

    int finalDamage = damage;
    if (defending) {
        finalDamage = std::max(1, damage / 2);
        // Defend expires immediately after receiving a successful enemy attack
        defending = false;
    }

    health = std::max(0, health - finalDamage);
}

void Character::heal(int amount) {
    if (amount <= 0) {
        return;
    }
    if (!isAlive()) {
        throw InvalidActionException("Cannot heal a defeated character.");
    }

    health = std::min(maxHealth, health + amount);
}

void Character::defend() {
    if (!isAlive()) {
        throw InvalidActionException("Defeated character cannot defend.");
    }
    defending = true;
}

void Character::beginTurn() {
    // Defend expires at the beginning of this character's next selected turn
    defending = false;
}

void Character::endTurn() {
    // Base hook for derived end-of-turn updates
}