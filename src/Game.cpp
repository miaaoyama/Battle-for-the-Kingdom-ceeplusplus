#include "Game.h"
#include "Character.h"
#include "Battlefield.h"
#include "CombatSystem.h"

#include <stdexcept>

Game::Game()
    : players{Player(1, "Player 1"),
              Player(2, "Player 2")},
      battlefield(std::make_unique<Battlefield>()),
      combatSystem(std::make_unique<CombatSystem>()),
      currentPlayerIndex(0),
      turnNumber(1),
      gameOver(false) {}

Game::~Game() = default;

void Game::initialize() {
    currentPlayerIndex = 0;
    turnNumber = 1;
    gameOver = false;

    battlefield->initialize();

    // TODO: Create Warrior, Archer, and Mage
    // for each player.

    // TODO: Place characters on the battlefield.

    // TODO: Distribute starting health potions.
}

void Game::beginTurn() {
    if (gameOver) {
        return;
    }

    // Character-specific effects will be updated
    // when the active character is selected.
}

void Game::endTurn() {
    if (gameOver) {
        return;
    }

    if (checkVictory()) {
        gameOver = true;
        return;
    }

    currentPlayerIndex = 1 - currentPlayerIndex;
    ++turnNumber;
}

bool Game::checkVictory() const {
    // An empty roster before setup is not a victory.
    if (players[0].getCharacters().empty() ||
        players[1].getCharacters().empty()) {
        return false;
    }

    return !players[0].hasLivingCharacters() ||
           !players[1].hasLivingCharacters();
}

int Game::getWinnerId() const {
    if (!checkVictory()) {
        return 0;
    }

    bool playerOneAlive = players[0].hasLivingCharacters();
    bool playerTwoAlive = players[1].hasLivingCharacters();

    if (playerOneAlive && !playerTwoAlive) {
        return players[0].getId();
    }

    if (playerTwoAlive && !playerOneAlive) {
        return players[1].getId();
    }

    return 0;
}

bool Game::isGameOver() const {
    return gameOver;
}

Player& Game::getCurrentPlayer() {
    return players[currentPlayerIndex];
}

const Player& Game::getCurrentPlayer() const {
    return players[currentPlayerIndex];
}

Player& Game::getPlayer(int index) {
    if (index < 0 || index >= 2) {
        throw std::out_of_range("Invalid player index.");
    }

    return players[index];
}

const Player& Game::getPlayer(int index) const {
    if (index < 0 || index >= 2) {
        throw std::out_of_range("Invalid player index.");
    }

    return players[index];
}

int Game::getTurnNumber() const {
    return turnNumber;
}

int Game::getCurrentPlayerIndex() const {
    return currentPlayerIndex;
}

Battlefield& Game::getBattlefield() {
    return *battlefield;
}

const Battlefield& Game::getBattlefield() const {
    return *battlefield;
}

CombatSystem& Game::getCombatSystem() {
    return *combatSystem;
}

const CombatSystem& Game::getCombatSystem() const {
    return *combatSystem;
}
