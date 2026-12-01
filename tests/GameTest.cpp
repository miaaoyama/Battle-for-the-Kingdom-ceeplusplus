#include "Game.h"
#include "Character.h"
#include "Battlefield.h"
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

    std::cout << "\nAll Game tests passed!\n";

    return 0;
}
