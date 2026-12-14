#ifndef MAGE_H
#define MAGE_H

#include "Character.h"

/*
 * ============================================================================
 * Purpose:
 *   High-damage spellcaster and healer (HP: 60, ATK: 30, MOV: 2, RNG: 1)
 *   equipped with limited-use Heal charges to restore allied health within
 *   range and line of sight.
 *
 * Member Variables Used:
 *   - healsRemaining (int)     : Remaining Heal ability charges for the game.
 *   - [Inherited] name, ownerId, health, maxHealth, attackStrength,
 *                 movementRange, attackRange, position, inventory, defending
 *
 * Related Functions & Collaborators:
 *   - Lifecycle      : Mage(), ~Mage()
 *   - Accessors      : getHealsRemaining(), getType()
 *   - Mutators       : setHealsRemaining()
 *   - Overrides      : useSpecialAbility(), getType()
 *   - Collaborators  : Character, Battlefield, Position, InvalidActionException
 * ============================================================================
 */
class Mage : public Character {
public:
    // ========================================================================
    // Constructors & Destructor
    // ========================================================================
    Mage(int ownerId, const Position& position);

    ~Mage() override = default;

    // ========================================================================
    // Getters
    // ========================================================================
    int getHealsRemaining() const;
    std::string getType() const override;

    // ========================================================================
    // Setters
    // ========================================================================
    void setHealsRemaining(int heals);

    // ========================================================================
    // Polymorphic Overrides
    // ========================================================================
    void useSpecialAbility(
        Battlefield& battlefield,
        Character* target
    ) override;

private:
    // ========================================================================
    // Member Variables & Contract Constants
    // ========================================================================
    int healsRemaining;

    static constexpr int MAGE_HEALTH = 60;
    static constexpr int MAGE_ATTACK = 30;
    static constexpr int MAGE_MOVEMENT = 2;
    static constexpr int MAGE_ATTACK_RANGE = 1;

    static constexpr int INITIAL_HEALS = 2;
    static constexpr int HEAL_AMOUNT = 20;
    static constexpr int HEAL_RANGE = 2;
};

#endif