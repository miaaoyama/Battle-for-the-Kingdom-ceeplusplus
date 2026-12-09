#include "CombatSystem.h"
#include "Battlefield.h"
#include "Character.h"
#include "Exceptions.h"
#include "Position.h"

bool CombatSystem::canAttack(const Character& attacker,
                             const Character& target,
                             const Battlefield& battlefield) const {
    return getAttackError(attacker, target, battlefield).empty();
}

void CombatSystem::attack(Character& attacker,
                          Character& target,
                          Battlefield& battlefield) {
    const std::string error = getAttackError(attacker, target, battlefield);
    if (!error.empty()) {
        throw InvalidActionException(error);
    }

    // Shield/Defend are applied inside takeDamage.
    target.takeDamage(attacker.getAttackStrength());
}

std::string CombatSystem::getAttackError(const Character& attacker,
                                         const Character& target,
                                         const Battlefield& battlefield) const {
    if (&attacker == &target) {
        return "A character cannot attack itself.";
    }
    if (!attacker.isAlive()) {
        return attacker.getName() + " has been eliminated and cannot attack.";
    }
    if (!target.isAlive()) {
        return target.getName() + " has already been eliminated.";
    }
    if (attacker.getOwnerId() == target.getOwnerId()) {
        return "You cannot attack your own character.";
    }

    const Position from = attacker.getPosition();
    const Position to = target.getPosition();
    if (battlefield.getCharacterAt(from) != &attacker ||
        battlefield.getCharacterAt(to) != &target) {
        return "Attacker or target is not on the battlefield.";
    }

    // No diagonals.
    if (!from.isInStraightLineWith(to)) {
        return "Attacks must be in a straight horizontal or vertical line.";
    }

    const int distance = from.distanceTo(to);
    if (distance > attacker.getAttackRange()) {
        return target.getName() + " is out of range (distance " +
               std::to_string(distance) + ", range " +
               std::to_string(attacker.getAttackRange()) + ").";
    }

    // Blocked shot (matters for Archer).
    if (!battlefield.hasLineOfSight(from, to)) {
        return "The shot is blocked by an obstacle or another character.";
    }

    return "";
}
