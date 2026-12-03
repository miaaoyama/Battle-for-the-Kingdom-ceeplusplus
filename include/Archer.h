#ifndef ARCHER_H
#define ARCHER_H

#include "Character.h"

/*
 * ============================================================================
 * Purpose:
 *   Ranged attacker (HP: 70, ATK: 20, MOV: 3, RNG: 3) capable of firing a
 *   high-damage Power Shot at an enemy within range and line of sight,
 *   becoming available again after two subsequent completed Archer turns.
 *
 * Member Variables Used:
 *   - powerShotCooldown (int)  : Remaining endTurn() cycles before ready (0 = ready).
 *   - [Inherited] name, ownerId, health, maxHealth, attackStrength,
 *                 movementRange, attackRange, position, inventory, defending
 *
 * Related Functions & Collaborators:
 *   - Lifecycle      : Archer(), ~Archer(), endTurn()
 *   - Accessors      : getPowerShotCooldown(), isPowerShotReady(), getType()
 *   - Mutators       : setPowerShotCooldown()
 *   - Overrides      : useSpecialAbility(), endTurn(), getType()
 *   - Collaborators  : Character, Battlefield, Position, InvalidActionException
 * ============================================================================
 */

class Archer : public Character {
public:
    // ========================================================================
    // Constructors & Destructor
    // ========================================================================
    Archer(int ownerId, const Position& position);

    ~Archer() override = default;

    // ========================================================================
    // Getters
    // ========================================================================
    int getPowerShotCooldown() const;
    bool isPowerShotReady() const;
    std::string getType() const override;

    // ========================================================================
    // Setters
    // ========================================================================
    void setPowerShotCooldown(int cooldown);

    // ========================================================================
    // Polymorphic & Turn Overrides
    // ========================================================================
    void useSpecialAbility(
        Battlefield& battlefield,
        Character* target
    ) override;

    void endTurn() override;

private:
    // ========================================================================
    // Member Variables & Contract Constants
    // ========================================================================
    int powerShotCooldown;

    static constexpr int ARCHER_HEALTH = 70;
    static constexpr int ARCHER_ATTACK = 20;
    static constexpr int ARCHER_MOVEMENT = 3;
    static constexpr int ARCHER_ATTACK_RANGE = 3;


    static constexpr int POWER_SHOT_COOLDOWN_CYCLES = 2;
    static constexpr int POWER_SHOT_DAMAGE = 35;
};

#endif