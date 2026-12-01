#include "Game.h"

#include <cassert>
#include <iostream>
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

    std::cout << "PASS: Turn switching\\n";
}

int main() {
    testGameConstruction();
    testPlayerAccess();
    testInvalidPlayerIndex();
    testVictoryBeforeInitialization();
    testTurnSwitching();

    std::cout << "\nAll Game tests passed!\n";

    return 0;
}
