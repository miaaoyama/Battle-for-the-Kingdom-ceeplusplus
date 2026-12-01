#include "Game.h"
#include "Character.h"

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

int main() {
    testGameConstruction();
    testPlayerAccess();
    testInvalidPlayerIndex();
    testVictoryBeforeInitialization();
    testTurnSwitching();
    testVictoryAfterElimination();
    testGameStopsAfterVictory();

    std::cout << "\nAll Game tests passed!\n";

    return 0;
}
