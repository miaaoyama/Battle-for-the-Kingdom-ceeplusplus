#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include "Position.h"
#include "Inventory.h"

// Forward declaration to avoid circular dependency with Battlefield.h
class Battlefield;

/**
 * ============================================================================
 * CLASS OVERVIEW: Character (Abstract Base Class)
 * ============================================================================
 *
 * Member Variables Used:
 *   - name (std::string)       : Display name of the character.
 *   - ownerId (int)            : Owning player ID (1 or 2).
 *   - health (int)             : Current hit points (clamped to 0..maxHealth).
 *   - maxHealth (int)          : Maximum hit point capacity.
 *   - attackStrength (int)     : Base damage dealt on standard attacks.
 *   - movementRange (int)      : Max BFS movement steps per turn.
 *   - attackRange (int)        : Max Manhattan distance for attacks/abilities.
 *   - position (Position)      : Current (row, column) coordinates (0-7).
 *   - inventory (Inventory)    : Character item container (capacity: 3).
 *   - defending (bool)         : True while Defend stance is active.
 *
 * Related Functions & Collaborators:
 *   - Lifecycle      : Character(), ~Character(), beginTurn(), endTurn()
 * 
 *   - Accessors      : getName(), getOwnerId(), getHealth(), getMaxHealth(),
 *                      getAttackStrength(), getMovementRange(), getAttackRange(),
 *                      isAlive(), getPosition(), getInventory(), isDefending()
 * 
 *   - Mutators       : setPosition(), setHealth(), setAttackStrength(),
 *                      setMovementRange(), setAttackRange(), setDefending()
 * 
 *   - Combat         : takeDamage(), heal(), defend()
 * 
 *   - Polymorphic    : getType() [pure virtual],
 *                      useSpecialAbility() [pure virtual]
 * 
 *   - Collaborators  : Position, Inventory, Battlefield, InvalidActionException
 * ============================================================================
 */


class Character {
public:
    // ========================================================================
    // Constructors & Destructor
    // ========================================================================
    Character(const std::string& name,
        int ownerId,
        int maxHealth,
        int attackStrength,
        int movementRange,
        int attackRange,
        const Position& position);

    virtual ~Character() = default;

    // ========================================================================
    // Getters
    // ========================================================================
    const std::string& getName() const;
    int getOwnerId() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getAttackStrength() const;
    int getMovementRange() const;
    int getAttackRange() const;

    bool isAlive() const;
    bool isDefending() const;

    Position getPosition() const;

    Inventory& getInventory();
    const Inventory& getInventory() const;

    // ========================================================================
    // Setters
    // ========================================================================
    void setPosition(const Position& position);
    void setHealth(int newHealth);
    void setAttackStrength(int newAttackStrength);
    void setMovementRange(int newMovementRange);
    void setAttackRange(int newAttackRange);
    void setDefending(bool isDefending);

    // ========================================================================
    // Core Combat & Turn Lifecycle
    // ========================================================================
    virtual void takeDamage(int damage);
    void heal(int amount);
    virtual void defend();

    virtual void beginTurn();
    virtual void endTurn();

    // ========================================================================
    // Polymorphic / Pure Virtual Interface
    // ========================================================================
    virtual std::string getType() const = 0;

    virtual void useSpecialAbility(
        Battlefield& battlefield,
        Character* target
    ) = 0;

protected:
    // ========================================================================
    // Member Variables (Accessible to Derived Classes)
    // ========================================================================
    std::string name;
    int ownerId;
    int health;
    int maxHealth;
    int attackStrength;
    int movementRange;
    int attackRange;
    Position position;
    Inventory inventory;
    bool defending;
};

#endif