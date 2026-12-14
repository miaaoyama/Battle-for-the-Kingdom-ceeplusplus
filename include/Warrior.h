#ifndef WARRIOR_H
#define WARRIOR_H

#include "Character.h"

/**
 * ============================================================================
 * CLASS OVERVIEW: Warrior (Derived from Character)
 * ============================================================================
 * 
 * Member Variables Used:
 *   - shieldActive (bool)      : True while Warrior's Shield is active.
 * 
 *   - [Inherited] name, ownerId, health, maxHealth, attackStrength,
 *                 movementRange, attackRange, position, inventory, defending
 *
 * Related Functions & Collaborators:
 *   - Lifecycle      : Warrior(), ~Warrior(), beginTurn()
 * 
 *   - Accessors      : isShieldActive(), getType()
 * 
 *   - Mutators       : setShieldActive()
 * 
 *   - Overrides      : useSpecialAbility(), takeDamage(), beginTurn(), getType()
 * 
 *   - Collaborators  : Character, Battlefield, Position, InvalidActionException
 * ============================================================================
 */

class Warrior : public Character {
public:
    // ========================================================================
    // Constructors & Destructor
    // ========================================================================
    Warrior(int ownerId, const Position& position);

    ~Warrior() override = default;

    // ========================================================================
    // Getters
    // ========================================================================
    bool isShieldActive() const;
    std::string getType() const override;

    // ========================================================================
    // Setters
    // ========================================================================
    void setShieldActive(bool active);

    // ========================================================================
    // Polymorphic & Combat Overrides
    // ========================================================================
    void useSpecialAbility(
        Battlefield& battlefield,
        Character* target
    ) override;

    void takeDamage(int damage) override;
    void beginTurn() override;
	void defend() override;

private:
    // ========================================================================
    // Member Variables & Contract Constants
    // ========================================================================
    bool shieldActive;

    static constexpr int WARRIOR_HEALTH = 100;
    static constexpr int WARRIOR_ATTACK = 25;
    static constexpr int WARRIOR_MOVEMENT = 2;
    static constexpr int WARRIOR_ATTACK_RANGE = 1;
};

#endif