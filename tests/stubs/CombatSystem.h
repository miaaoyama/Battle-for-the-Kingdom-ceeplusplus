#ifndef TEST_STUB_COMBAT_SYSTEM_H
#define TEST_STUB_COMBAT_SYSTEM_H

#include "Character.h"
#include "Battlefield.h"
#include <stdexcept>

class CombatSystem {
private:
    bool attackAllowed = true;
    bool eliminateOnAttack = false;
    int attackCalls = 0;

public:
    bool canAttack(
        const Character&,
        const Character&,
        const Battlefield&
    ) const {
        return attackAllowed;
    }

    void attack(
        Character&,
        Character& target,
        Battlefield& battlefield
    ) {
        (void)battlefield;

        if (!attackAllowed) {
            throw std::runtime_error("Attack rejected.");
        }

        ++attackCalls;

        if (eliminateOnAttack) {
            target.eliminate();
        }
    }

    void setAttackAllowed(bool allowed) {
        attackAllowed = allowed;
    }

    void setEliminateOnAttack(bool value) {
        eliminateOnAttack = value;
    }

    int getAttackCalls() const {
        return attackCalls;
    }
};

#endif
