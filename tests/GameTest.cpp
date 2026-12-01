#include "Game.h"
#include "Character.h"
#include "Battlefield.h"
#include "CombatSystem.h"
#include "Position.h"

#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>

void testGameConstruction() {
    Game game;

    assert(game.getTurnNumber() == 1);
    assert(game.getCurrentPlayerIndex() == 0);
    assert(!game.isGameOver());

    std::cout << "PASS: Game construction\n";
}

void testPlayerAccess() {
    Game game;

    assert(game.getPlayer(0).getId() == 1);
    assert(game.getPlayer(1).getId() == 2);
    assert(game.getCurrentPlayer().getId() == 1);

    std::cout << "PASS: Player access\n";
}

void testInvalidPlayerIndex() {
    Game game;

    bool exceptionCaught = false;

    try {
        game.getPlayer(2);
    } catch (const std::out_of_range&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    std::cout << "PASS: Invalid player index\n";
}

void testVictoryBeforeInitialization() {
    Game game;

    assert(!game.checkVictory());

    std::cout << "PASS: No premature victory\n";
}


void testTurnSwitching() {
    Game game;

    assert(game.getCurrentPlayerIndex() == 0);
    assert(game.getTurnNumber() == 1);

    game.endTurn();

    assert(game.getCurrentPlayerIndex() == 1);
    assert(game.getTurnNumber() == 2);

    game.endTurn();

    assert(game.getCurrentPlayerIndex() == 0);
    assert(game.getTurnNumber() == 3);

    std::cout << "PASS: Turn switching\n";
}


void testVictoryAfterElimination() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    assert(!game.checkVictory());

    game.getPlayer(1).getCharacter(0)->eliminate();

    assert(game.checkVictory());

    std::cout << "PASS: Victory after elimination\n";
}

void testGameStopsAfterVictory() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.getPlayer(1).getCharacter(0)->eliminate();

    game.endTurn();

    assert(game.isGameOver());
    assert(game.getTurnNumber() == 1);
    assert(game.getCurrentPlayerIndex() == 0);

    game.endTurn();

    assert(game.getTurnNumber() == 1);
    assert(game.getCurrentPlayerIndex() == 0);

    std::cout << "PASS: Game stops after victory\n";
}


void testNoWinner() {
    Game game;

    assert(game.getWinnerId() == 0);

    std::cout << "PASS: No winner before setup\n";
}

void testPlayerOneWins() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.getPlayer(1).getCharacter(0)->eliminate();

    assert(game.getWinnerId() == 1);

    std::cout << "PASS: Player 1 victory\n";
}

void testPlayerTwoWins() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.getPlayer(0).getCharacter(0)->eliminate();

    assert(game.getWinnerId() == 2);

    std::cout << "PASS: Player 2 victory\n";
}


void testCharacterSelection() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    Character* character = game.getPlayer(0).getCharacter(0);

    assert(game.getActiveCharacter() == nullptr);

    game.selectCharacter(0);

    assert(game.getActiveCharacter() == character);
    assert(character->getBeginTurnCalls() == 1);

    std::cout << "PASS: Character selection\n";
}

void testInvalidCharacterSelection() {
    Game game;

    bool rejected = false;
    try {
        game.selectCharacter(0);
    } catch (const std::out_of_range&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getActiveCharacter() == nullptr);
    assert(game.getTurnNumber() == 1);

    std::cout << "PASS: Invalid character selection\n";
}

void testEliminatedCharacterSelection() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    game.getPlayer(0).getCharacter(0)->eliminate();

    bool rejected = false;
    try {
        game.selectCharacter(0);
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getActiveCharacter() == nullptr);

    std::cout << "PASS: Eliminated character rejection\n";
}

void testDuplicateSelection() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    game.selectCharacter(0);

    bool rejected = false;
    try {
        game.selectCharacter(1);
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getActiveCharacter() ==
           game.getPlayer(0).getCharacter(0));

    std::cout << "PASS: Duplicate selection rejection\n";
}

void testSelectionResetsAfterTurn() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* first = game.getPlayer(0).getCharacter(0);

    game.selectCharacter(0);
    game.endTurn();

    assert(game.getActiveCharacter() == nullptr);
    assert(first->getEndTurnCalls() == 1);
    assert(game.getCurrentPlayerIndex() == 1);

    game.selectCharacter(0);

    assert(game.getActiveCharacter() ==
           game.getPlayer(1).getCharacter(0));
    assert(game.getActiveCharacter()->getBeginTurnCalls() == 1);

    std::cout << "PASS: Selection resets after turn\n";
}


void testInitialTurnState() {
    Game game;

    assert(!game.hasMoved());
    assert(!game.hasActed());

    std::cout << "PASS: Initial turn state\n";
}

void testMovementTracking() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    game.selectCharacter(0);
    game.markMoved();

    assert(game.hasMoved());
    assert(!game.hasActed());

    std::cout << "PASS: Movement tracking\n";
}

void testDuplicateMovementRejected() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    game.selectCharacter(0);
    game.markMoved();

    bool rejected = false;

    try {
        game.markMoved();
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.hasMoved());

    std::cout << "PASS: Duplicate movement rejected\n";
}

void testActionTracking() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    game.selectCharacter(0);
    game.markActed();

    assert(game.hasActed());

    bool rejected = false;

    try {
        game.markActed();
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);

    std::cout << "PASS: Action tracking\n";
}

void testTurnStateReset() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.selectCharacter(0);
    game.markMoved();
    game.markActed();

    assert(game.hasMoved());
    assert(game.hasActed());

    game.endTurn();

    assert(!game.hasMoved());
    assert(!game.hasActed());
    assert(game.getActiveCharacter() == nullptr);
    assert(game.getCurrentPlayerIndex() == 1);

    std::cout << "PASS: Turn state reset\n";
}


void testSuccessfulMovement() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    game.selectCharacter(0);
    game.moveActiveCharacter(Position(1, 0));

    assert(game.hasMoved());
    assert(!game.hasActed());
    assert(game.getBattlefield().getMovementCalls() == 1);
    assert(game.getTurnNumber() == 1);

    std::cout << "PASS: Successful movement\n";
}

void testInvalidMovementRetry() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    game.selectCharacter(0);
    game.getBattlefield().setMovementAllowed(false);

    bool rejected = false;

    try {
        game.moveActiveCharacter(Position(1, 0));
    } catch (const std::runtime_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(!game.hasMoved());
    assert(game.getTurnNumber() == 1);
    assert(game.getBattlefield().getMovementCalls() == 0);

    game.getBattlefield().setMovementAllowed(true);
    game.moveActiveCharacter(Position(1, 0));

    assert(game.hasMoved());
    assert(game.getBattlefield().getMovementCalls() == 1);

    std::cout << "PASS: Invalid movement allows retry\n";
}

void testSecondMovementRejected() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    game.selectCharacter(0);
    game.moveActiveCharacter(Position(1, 0));

    bool rejected = false;

    try {
        game.moveActiveCharacter(Position(2, 0));
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getBattlefield().getMovementCalls() == 1);

    std::cout << "PASS: Second movement rejected\n";
}

void testMovementWithoutSelection() {
    Game game;

    bool rejected = false;

    try {
        game.moveActiveCharacter(Position(1, 0));
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(!game.hasMoved());
    assert(game.getBattlefield().getMovementCalls() == 0);

    std::cout << "PASS: Movement requires selection\n";
}

void testMovementAfterAction() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    game.selectCharacter(0);
    game.markActed();

    bool rejected = false;

    try {
        game.moveActiveCharacter(Position(1, 0));
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(!game.hasMoved());
    assert(game.getBattlefield().getMovementCalls() == 0);

    std::cout << "PASS: Movement after action rejected\n";
}

void testMovementNextTurn() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.selectCharacter(0);
    game.moveActiveCharacter(Position(1, 0));
    game.endTurn();

    assert(!game.hasMoved());

    game.selectCharacter(0);
    game.moveActiveCharacter(Position(6, 7));

    assert(game.hasMoved());
    assert(game.getCurrentPlayerIndex() == 1);
    assert(game.getBattlefield().getMovementCalls() == 2);

    std::cout << "PASS: Movement available next turn\n";
}


void testSuccessfulAttack() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* attacker = game.getPlayer(0).getCharacter(0);
    Character* target = game.getPlayer(1).getCharacter(0);

    game.selectCharacter(0);
    game.attackWithActiveCharacter(*target);

    assert(game.getCombatSystem().getAttackCalls() == 1);
    assert(game.getCurrentPlayerIndex() == 1);
    assert(game.getTurnNumber() == 2);
    assert(game.getActiveCharacter() == nullptr);
    assert(attacker->getEndTurnCalls() == 1);
    assert(!game.isGameOver());

    std::cout << "PASS: Successful attack ends turn\n";
}

void testInvalidAttackRetry() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.selectCharacter(0);

    Character* target = game.getPlayer(1).getCharacter(0);

    game.getCombatSystem().setAttackAllowed(false);

    bool rejected = false;

    try {
        game.attackWithActiveCharacter(*target);
    } catch (const std::runtime_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(!game.hasActed());
    assert(game.getTurnNumber() == 1);
    assert(game.getActiveCharacter() != nullptr);
    assert(game.getActiveCharacter()->getEndTurnCalls() == 0);
    assert(game.getCombatSystem().getAttackCalls() == 0);

    game.getCombatSystem().setAttackAllowed(true);
    game.attackWithActiveCharacter(*target);

    assert(game.getTurnNumber() == 2);
    assert(game.getCombatSystem().getAttackCalls() == 1);

    std::cout << "PASS: Invalid attack allows retry\n";
}

void testFriendlyAttackRejected() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    game.selectCharacter(0);

    bool rejected = false;

    try {
        game.attackWithActiveCharacter(
            *game.getPlayer(0).getCharacter(1)
        );
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(!game.hasActed());
    assert(game.getCombatSystem().getAttackCalls() == 0);
    assert(game.getTurnNumber() == 1);

    std::cout << "PASS: Friendly attack rejected\n";
}

void testEliminatedTargetRejected() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* target = game.getPlayer(1).getCharacter(0);
    target->eliminate();

    game.selectCharacter(0);

    bool rejected = false;

    try {
        game.attackWithActiveCharacter(*target);
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(!game.hasActed());
    assert(game.getCombatSystem().getAttackCalls() == 0);

    std::cout << "PASS: Eliminated target rejected\n";
}

void testAttackWithoutSelection() {
    Game game;

    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    bool rejected = false;

    try {
        game.attackWithActiveCharacter(
            *game.getPlayer(1).getCharacter(0)
        );
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getCombatSystem().getAttackCalls() == 0);
    assert(game.getTurnNumber() == 1);

    std::cout << "PASS: Attack requires selection\n";
}

void testAttackEliminatesCharacter() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* target = game.getPlayer(1).getCharacter(0);

    game.selectCharacter(0);
    game.getCombatSystem().setEliminateOnAttack(true);
    game.attackWithActiveCharacter(*target);

    assert(!target->isAlive());
    assert(game.getBattlefield().getRemovalCalls() == 1);
    assert(game.getPlayer(1).getLivingCharacterCount() == 1);
    assert(!game.isGameOver());
    assert(game.getTurnNumber() == 2);

    std::cout << "PASS: Eliminated character removed\n";
}

void testWinningAttack() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* attacker = game.getPlayer(0).getCharacter(0);
    Character* target = game.getPlayer(1).getCharacter(0);

    game.selectCharacter(0);
    game.getCombatSystem().setEliminateOnAttack(true);
    game.attackWithActiveCharacter(*target);

    assert(game.isGameOver());
    assert(game.getWinnerId() == 1);
    assert(game.getBattlefield().getRemovalCalls() == 1);
    assert(game.getActiveCharacter() == nullptr);
    assert(attacker->getEndTurnCalls() == 1);
    assert(game.getTurnNumber() == 1);

    std::cout << "PASS: Winning attack ends game\n";
}


void testDefendEndsTurn() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* character = game.getPlayer(0).getCharacter(0);
    game.selectCharacter(0);
    game.defendWithActiveCharacter();

    assert(character->getDefendCalls() == 1);
    assert(character->getEndTurnCalls() == 1);
    assert(game.getCurrentPlayerIndex() == 1);
    assert(game.getTurnNumber() == 2);
    assert(game.getActiveCharacter() == nullptr);

    std::cout << "PASS: Defend completes turn\n";
}

void testDefendAfterMovement() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.selectCharacter(0);
    game.moveActiveCharacter(Position(1, 0));
    game.defendWithActiveCharacter();

    assert(game.getPlayer(0).getCharacter(0)->getDefendCalls() == 1);
    assert(game.getBattlefield().getMovementCalls() == 1);
    assert(game.getTurnNumber() == 2);
    assert(!game.hasMoved());

    std::cout << "PASS: Defend after movement\n";
}

void testDefendRequiresSelection() {
    Game game;

    bool rejected = false;
    try {
        game.defendWithActiveCharacter();
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);
    assert(game.getCurrentPlayerIndex() == 0);

    std::cout << "PASS: Defend requires selection\n";
}

void testPassTurn() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* character = game.getPlayer(0).getCharacter(0);
    game.selectCharacter(0);
    game.passTurn();

    assert(character->getEndTurnCalls() == 1);
    assert(character->getDefendCalls() == 0);
    assert(game.getCurrentPlayerIndex() == 1);
    assert(game.getTurnNumber() == 2);
    assert(game.getActiveCharacter() == nullptr);

    std::cout << "PASS: Pass completes turn\n";
}

void testPassAfterMovement() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.selectCharacter(0);
    game.moveActiveCharacter(Position(1, 0));
    game.passTurn();

    assert(game.getBattlefield().getMovementCalls() == 1);
    assert(game.getCurrentPlayerIndex() == 1);
    assert(game.getTurnNumber() == 2);
    assert(!game.hasMoved());

    std::cout << "PASS: Pass after movement\n";
}

void testPassRequiresSelection() {
    Game game;

    bool rejected = false;
    try {
        game.passTurn();
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);
    assert(game.getCurrentPlayerIndex() == 0);

    std::cout << "PASS: Pass requires selection\n";
}


void testAbilityWithoutTarget() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* actor = game.getPlayer(0).getCharacter(0);

    game.selectCharacter(0);
    game.useActiveSpecialAbility();

    assert(actor->getSpecialAbilityCalls() == 1);
    assert(actor->getEndTurnCalls() == 1);
    assert(game.getTurnNumber() == 2);
    assert(game.getActiveCharacter() == nullptr);

    std::cout << "PASS: Ability without target\n";
}

void testAbilityWithTarget() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* actor = game.getPlayer(0).getCharacter(0);
    Character* target = game.getPlayer(1).getCharacter(0);

    game.selectCharacter(0);
    game.useActiveSpecialAbility(target);

    assert(actor->getSpecialAbilityCalls() == 1);
    assert(game.getTurnNumber() == 2);
    assert(game.getBattlefield().getRemovalCalls() == 0);

    std::cout << "PASS: Ability with registered target\n";
}

void testAbilityRetry() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.selectCharacter(0);
    Character* actor = game.getActiveCharacter();
    actor->setAbilityAllowed(false);

    bool rejected = false;
    try {
        game.useActiveSpecialAbility();
    } catch (const std::runtime_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(!game.hasActed());
    assert(game.getTurnNumber() == 1);
    assert(actor->getEndTurnCalls() == 0);
    assert(actor->getSpecialAbilityCalls() == 0);

    actor->setAbilityAllowed(true);
    game.useActiveSpecialAbility();

    assert(actor->getSpecialAbilityCalls() == 1);
    assert(game.getTurnNumber() == 2);

    std::cout << "PASS: Rejected ability allows retry\n";
}

void testUnregisteredAbilityTarget() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    Character outsider(2);
    game.selectCharacter(0);

    bool rejected = false;
    try {
        game.useActiveSpecialAbility(&outsider);
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);
    assert(game.getActiveCharacter()->getSpecialAbilityCalls() == 0);

    std::cout << "PASS: Unregistered ability target rejected\n";
}

void testAbilityRequiresSelection() {
    Game game;

    bool rejected = false;
    try {
        game.useActiveSpecialAbility();
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);

    std::cout << "PASS: Ability requires selection\n";
}

void testAbilityElimination() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* previous = game.getPlayer(1).getCharacter(0);
    Character* target = game.getPlayer(1).getCharacter(1);

    previous->eliminate();
    game.getBattlefield().removeCharacter(*previous);

    game.selectCharacter(0);
    game.getActiveCharacter()->setEliminateAbilityTarget(true);
    game.useActiveSpecialAbility(target);

    assert(!target->isAlive());
    assert(game.getBattlefield().getRemovalCalls() == 2);
    assert(game.getPlayer(1).getLivingCharacterCount() == 1);
    assert(!game.isGameOver());
    assert(game.getTurnNumber() == 2);

    std::cout << "PASS: Ability elimination without duplicate removal\n";
}

void testWinningAbility() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.selectCharacter(0);
    game.getActiveCharacter()->setEliminateAbilityTarget(true);
    game.useActiveSpecialAbility(
        game.getPlayer(1).getCharacter(0)
    );

    assert(game.isGameOver());
    assert(game.getWinnerId() == 1);
    assert(game.getBattlefield().getRemovalCalls() == 1);
    assert(game.getActiveCharacter() == nullptr);

    std::cout << "PASS: Winning ability ends game\n";
}

void testUnregisteredAttackTarget() {
    Game game;
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    Character outsider(2);
    game.selectCharacter(0);

    bool rejected = false;
    try {
        game.attackWithActiveCharacter(outsider);
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);
    assert(game.getCombatSystem().getAttackCalls() == 0);

    std::cout << "PASS: Unregistered attack target rejected\n";
}


void testUseInventoryItem() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* actor = game.getPlayer(0).getCharacter(0);

    game.selectCharacter(0);
    game.useActiveCharacterItem(0);

    assert(actor->getInventory().getUseCalls() == 1);
    assert(actor->getInventory().getLastIndex() == 0);
    assert(actor->getEndTurnCalls() == 1);
    assert(game.getTurnNumber() == 2);
    assert(game.getActiveCharacter() == nullptr);

    std::cout << "PASS: Item use completes turn\n";
}

void testInvalidItemAllowsRetry() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.selectCharacter(0);
    Character* actor = game.getActiveCharacter();

    actor->getInventory().setUseAllowed(false);

    bool rejected = false;

    try {
        game.useActiveCharacterItem(0);
    } catch (const std::runtime_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(!game.hasActed());
    assert(game.getTurnNumber() == 1);
    assert(actor->getInventory().getUseCalls() == 0);
    assert(actor->getEndTurnCalls() == 0);

    actor->getInventory().setUseAllowed(true);
    game.useActiveCharacterItem(0);

    assert(actor->getInventory().getUseCalls() == 1);
    assert(game.getTurnNumber() == 2);

    std::cout << "PASS: Invalid item use allows retry\n";
}

void testItemRequiresSelection() {
    Game game;

    bool rejected = false;

    try {
        game.useActiveCharacterItem(0);
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);

    std::cout << "PASS: Item use requires selection\n";
}

void testItemAfterMovement() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    game.selectCharacter(0);
    game.moveActiveCharacter(Position(1, 0));
    game.useActiveCharacterItem(0);

    assert(game.getBattlefield().getMovementCalls() == 1);
    assert(game.getPlayer(0).getCharacter(0)
               ->getInventory().getUseCalls() == 1);
    assert(game.getTurnNumber() == 2);
    assert(!game.hasMoved());

    std::cout << "PASS: Item use after movement\n";
}


void testSuccessfulTransfer() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* actor = game.getPlayer(0).getCharacter(0);
    Character* recipient = game.getPlayer(0).getCharacter(1);

    actor->setPosition(Position(0, 0));
    recipient->setPosition(Position(0, 1));

    game.selectCharacter(0);
    game.transferActiveCharacterItem(0, *recipient);

    assert(actor->getInventory().getTransferCalls() == 1);
    assert(recipient->getInventory().getReceivedCalls() == 1);
    assert(actor->getEndTurnCalls() == 1);
    assert(game.getTurnNumber() == 2);
    assert(game.getActiveCharacter() == nullptr);

    std::cout << "PASS: Successful item transfer\n";
}

void testInvalidTransferAllowsRetry() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    Character* actor = game.getPlayer(0).getCharacter(0);
    Character* recipient = game.getPlayer(0).getCharacter(1);

    recipient->setPosition(Position(0, 1));

    game.selectCharacter(0);
    actor->getInventory().setTransferAllowed(false);

    bool rejected = false;

    try {
        game.transferActiveCharacterItem(0, *recipient);
    } catch (const std::runtime_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);
    assert(!game.hasActed());
    assert(actor->getEndTurnCalls() == 0);
    assert(actor->getInventory().getTransferCalls() == 0);
    assert(recipient->getInventory().getReceivedCalls() == 0);

    actor->getInventory().setTransferAllowed(true);
    game.transferActiveCharacterItem(0, *recipient);

    assert(game.getTurnNumber() == 2);

    std::cout << "PASS: Invalid transfer allows retry\n";
}

void testNonAdjacentTransferRejected() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    Character* recipient = game.getPlayer(0).getCharacter(1);
    recipient->setPosition(Position(3, 3));

    game.selectCharacter(0);

    bool rejected = false;

    try {
        game.transferActiveCharacterItem(0, *recipient);
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);
    assert(game.getActiveCharacter()
               ->getInventory().getTransferCalls() == 0);

    std::cout << "PASS: Non-adjacent transfer rejected\n";
}

void testEnemyTransferRejected() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(1).addCharacter(
        std::make_unique<Character>(2)
    );

    Character* recipient = game.getPlayer(1).getCharacter(0);
    recipient->setPosition(Position(0, 1));

    game.selectCharacter(0);

    bool rejected = false;

    try {
        game.transferActiveCharacterItem(0, *recipient);
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);
    assert(recipient->getInventory().getReceivedCalls() == 0);

    std::cout << "PASS: Enemy transfer rejected\n";
}

void testSelfTransferRejected() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    game.selectCharacter(0);

    bool rejected = false;

    try {
        game.transferActiveCharacterItem(
            0, *game.getActiveCharacter()
        );
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);

    std::cout << "PASS: Self transfer rejected\n";
}

void testEliminatedRecipientRejected() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );
    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    Character* recipient = game.getPlayer(0).getCharacter(1);

    recipient->setPosition(Position(0, 1));
    recipient->eliminate();

    game.selectCharacter(0);

    bool rejected = false;

    try {
        game.transferActiveCharacterItem(0, *recipient);
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);

    std::cout << "PASS: Eliminated recipient rejected\n";
}

void testTransferRequiresSelection() {
    Game game;

    game.getPlayer(0).addCharacter(
        std::make_unique<Character>(1)
    );

    bool rejected = false;

    try {
        game.transferActiveCharacterItem(
            0, *game.getPlayer(0).getCharacter(0)
        );
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getTurnNumber() == 1);

    std::cout << "PASS: Transfer requires selection\n";
}


void testFullGameInitialization() {
    Game game;
    game.initialize();

    assert(game.getPlayer(0).getCharacters().size() == 3);
    assert(game.getPlayer(1).getCharacters().size() == 3);
    assert(game.getBattlefield().getPlacementCalls() == 6);

    assert(game.getTurnNumber() == 1);
    assert(game.getCurrentPlayerIndex() == 0);
    assert(game.getActiveCharacter() == nullptr);
    assert(!game.isGameOver());
    assert(!game.checkVictory());

    std::cout << "PASS: Full game initialization\n";
}

void testStartingCharacterTypes() {
    Game game;
    game.initialize();

    for (int player = 0; player < 2; ++player) {
        assert(game.getPlayer(player).getCharacter(0)
                   ->getType() == "Warrior");
        assert(game.getPlayer(player).getCharacter(1)
                   ->getType() == "Archer");
        assert(game.getPlayer(player).getCharacter(2)
                   ->getType() == "Mage");

        for (int index = 0; index < 3; ++index) {
            assert(game.getPlayer(player).getCharacter(index)
                       ->getOwnerId() == player + 1);
        }
    }

    std::cout << "PASS: Starting character types and owners\n";
}

void testStartingPositions() {
    Game game;
    game.initialize();

    const int rows[2][3] = {{0, 0, 0}, {7, 7, 7}};
    const int columns[2][3] = {{0, 1, 2}, {5, 6, 7}};

    for (int player = 0; player < 2; ++player) {
        for (int index = 0; index < 3; ++index) {
            Position position =
                game.getPlayer(player).getCharacter(index)
                    ->getPosition();

            assert(position.getRow() == rows[player][index]);
            assert(position.getColumn() == columns[player][index]);
        }
    }

    std::cout << "PASS: Starting positions\n";
}

void testStartingPotions() {
    Game game;
    game.initialize();

    for (int player = 0; player < 2; ++player) {
        assert(game.getPlayer(player).getCharacter(0)
                   ->getInventory().getItemCount() == 1);
        assert(game.getPlayer(player).getCharacter(1)
                   ->getInventory().getItemCount() == 1);
        assert(game.getPlayer(player).getCharacter(2)
                   ->getInventory().getItemCount() == 0);
    }

    std::cout << "PASS: Starting potions\n";
}

void testDuplicateInitializationRejected() {
    Game game;
    game.initialize();

    bool rejected = false;

    try {
        game.initialize();
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(game.getPlayer(0).getCharacters().size() == 3);
    assert(game.getPlayer(1).getCharacters().size() == 3);
    assert(game.getBattlefield().getPlacementCalls() == 6);

    std::cout << "PASS: Duplicate initialization rejected\n";
}

void testSelectCharacterAfterInitialization() {
    Game game;
    game.initialize();

    Character* warrior = game.getPlayer(0).getCharacter(0);

    game.selectCharacter(0);

    assert(game.getActiveCharacter() == warrior);
    assert(warrior->getBeginTurnCalls() == 1);

    game.passTurn();

    assert(game.getTurnNumber() == 2);
    assert(game.getCurrentPlayerIndex() == 1);

    std::cout << "PASS: First turn after initialization\n";
}

int main() {
    testGameConstruction();
    testPlayerAccess();
    testInvalidPlayerIndex();
    testVictoryBeforeInitialization();
    testTurnSwitching();
    testVictoryAfterElimination();
    testGameStopsAfterVictory();
    testNoWinner();
    testPlayerOneWins();
    testPlayerTwoWins();
    testCharacterSelection();
    testInvalidCharacterSelection();
    testEliminatedCharacterSelection();
    testDuplicateSelection();
    testSelectionResetsAfterTurn();
    testInitialTurnState();
    testMovementTracking();
    testDuplicateMovementRejected();
    testActionTracking();
    testTurnStateReset();
    testSuccessfulMovement();
    testInvalidMovementRetry();
    testSecondMovementRejected();
    testMovementWithoutSelection();
    testMovementAfterAction();
    testMovementNextTurn();
    testSuccessfulAttack();
    testInvalidAttackRetry();
    testFriendlyAttackRejected();
    testEliminatedTargetRejected();
    testAttackWithoutSelection();
    testAttackEliminatesCharacter();
    testWinningAttack();
    testDefendEndsTurn();
    testDefendAfterMovement();
    testDefendRequiresSelection();
    testPassTurn();
    testPassAfterMovement();
    testPassRequiresSelection();
    testAbilityWithoutTarget();
    testAbilityWithTarget();
    testAbilityRetry();
    testUnregisteredAbilityTarget();
    testAbilityRequiresSelection();
    testAbilityElimination();
    testWinningAbility();
    testUnregisteredAttackTarget();
    testUseInventoryItem();
    testInvalidItemAllowsRetry();
    testItemRequiresSelection();
    testItemAfterMovement();
    testSuccessfulTransfer();
    testInvalidTransferAllowsRetry();
    testNonAdjacentTransferRejected();
    testEnemyTransferRejected();
    testSelfTransferRejected();
    testEliminatedRecipientRejected();
    testTransferRequiresSelection();
    testFullGameInitialization();
    testStartingCharacterTypes();
    testStartingPositions();
    testStartingPotions();
    testDuplicateInitializationRejected();
    testSelectCharacterAfterInitialization();

    std::cout << "\nAll Game tests passed!\n";

    return 0;
}
