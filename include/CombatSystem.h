#ifndef COMBAT_SYSTEM_H
#define COMBAT_SYSTEM_H

#include <string>

class Character;
class Battlefield;

// Handles normal attacks.
class CombatSystem {
public:
    CombatSystem() = default;

    bool canAttack(const Character& attacker,
                   const Character& target,
                   const Battlefield& battlefield) const;

    // Throws InvalidActionException if not allowed.
    void attack(Character& attacker,
                Character& target,
                Battlefield& battlefield);

    // Reason the attack fails, or "" if it's fine.
    std::string getAttackError(const Character& attacker,
                               const Character& target,
                               const Battlefield& battlefield) const;
};

#endif
