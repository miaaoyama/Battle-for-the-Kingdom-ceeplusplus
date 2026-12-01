#include "Game.h"
#include "Character.h"
#include "Battlefield.h"
#include "CombatSystem.h"
#include "Inventory.h"
#include "Position.h"
#include "Warrior.h"
#include "Archer.h"
#include "Mage.h"
#include "HealthPotion.h"

#include <stdexcept>

Game::Game()
    : players{Player(1, "Player 1"),
              Player(2, "Player 2")},
      battlefield(std::make_unique<Battlefield>()),
      combatSystem(std::make_unique<CombatSystem>()),
      currentPlayerIndex(0),
      turnNumber(1),
      gameOver(false),
      activeCharacter(nullptr),
      movedThisTurn(false),
      actedThisTurn(false) {}

Game::~Game() = default;

void Game::initialize() {
    if (!players[0].getCharacters().empty() ||
        !players[1].getCharacters().empty()) {
        throw std::logic_error(
            "Game already has characters. "
            "Create a new Game to start again."
        );
    }

    activeCharacter = nullptr;
    movedThisTurn = false;
    actedThisTurn = false;
    currentPlayerIndex = 0;
    turnNumber = 1;
    gameOver = false;

    battlefield->initialize();

    const Position startingPositions[2][3] = {
        {Position(0, 0), Position(0, 1), Position(0, 2)},
        {Position(7, 5), Position(7, 6), Position(7, 7)}
    };

    for (int playerIndex = 0; playerIndex < 2; ++playerIndex) {
        Player& player = players[playerIndex];
        int ownerId = player.getId();

        player.addCharacter(std::make_unique<Warrior>(
            ownerId, startingPositions[playerIndex][0]
        ));
        player.addCharacter(std::make_unique<Archer>(
            ownerId, startingPositions[playerIndex][1]
        ));
        player.addCharacter(std::make_unique<Mage>(
            ownerId, startingPositions[playerIndex][2]
        ));

        for (int characterIndex = 0; characterIndex < 3;
             ++characterIndex) {
            Character* character =
                player.getCharacter(characterIndex);

            battlefield->placeCharacter(*character);

            if (characterIndex < 2) {
                character->getInventory().addItem(
                    std::make_unique<HealthPotion>()
                );
            }
        }
    }
}

void Game::beginTurn() {
    if (gameOver) {
        return;
    }

    // Character-specific effects will be updated
    // when the active character is selected.
}

void Game::selectCharacter(int index) {
    if (gameOver) {
        throw std::logic_error("Game is over.");
    }

    if (activeCharacter != nullptr) {
        throw std::logic_error(
            "A character is already selected."
        );
    }

    Character* selected = getCurrentPlayer().getCharacter(index);

    if (selected == nullptr) {
        throw std::out_of_range("Invalid character index.");
    }

    if (!selected->isAlive()) {
        throw std::logic_error(
            "Cannot select an eliminated character."
        );
    }

    activeCharacter = selected;
    movedThisTurn = false;
    actedThisTurn = false;
    activeCharacter->beginTurn();
}

Character* Game::getActiveCharacter() {
    return activeCharacter;
}

const Character* Game::getActiveCharacter() const {
    return activeCharacter;
}

bool Game::hasMoved() const {
    return movedThisTurn;
}

bool Game::hasActed() const {
    return actedThisTurn;
}

void Game::moveActiveCharacter(
    const Position& destination
) {
    if (gameOver || activeCharacter == nullptr ||
        !activeCharacter->isAlive() ||
        movedThisTurn || actedThisTurn) {
        throw std::logic_error("Movement is not available.");
    }

    if (!battlefield->canMove(*activeCharacter, destination)) {
        throw std::runtime_error("Invalid movement.");
    }

    battlefield->moveCharacter(*activeCharacter, destination);
    markMoved();
}

void Game::markMoved() {
    if (gameOver || activeCharacter == nullptr ||
        movedThisTurn || actedThisTurn) {
        throw std::logic_error("Movement is not available.");
    }

    movedThisTurn = true;
}

void Game::attackWithActiveCharacter(
    Character& target
) {
    if (gameOver || activeCharacter == nullptr ||
        !activeCharacter->isAlive() || actedThisTurn) {
        throw std::logic_error("Attack is not available.");
    }

    if (&target == activeCharacter ||
        !target.isAlive() ||
        target.getOwnerId() == activeCharacter->getOwnerId()) {
        throw std::logic_error("Invalid attack target.");
    }

    bool registered = false;

    for (const auto& member :
         players[1 - currentPlayerIndex].getCharacters()) {
        if (member.get() == &target) {
            registered = true;
            break;
        }
    }

    if (!registered) {
        throw std::logic_error("Target is not an opponent.");
    }

    if (!combatSystem->canAttack(
            *activeCharacter, target, *battlefield)) {
        throw std::runtime_error("Attack is not allowed.");
    }

    combatSystem->attack(
        *activeCharacter, target, *battlefield
    );

    if (!target.isAlive()) {
        battlefield->removeCharacter(target);
    }

    markActed();
    endTurn();
}

void Game::useActiveSpecialAbility(
    Character* target
) {
    if (gameOver || activeCharacter == nullptr ||
        !activeCharacter->isAlive() || actedThisTurn) {
        throw std::logic_error("Special ability is not available.");
    }

    if (target != nullptr) {
        bool registered = false;

        for (int playerIndex = 0; playerIndex < 2; ++playerIndex) {
            for (const auto& member :
                 players[playerIndex].getCharacters()) {
                if (member.get() == target) {
                    registered = true;
                    break;
                }
            }
        }

        if (!registered || !target->isAlive()) {
            throw std::logic_error("Invalid ability target.");
        }
    }

    activeCharacter->useSpecialAbility(*battlefield, target);

    if (target != nullptr && !target->isAlive()) {
        battlefield->removeCharacter(*target);
    }

    markActed();
    endTurn();
}

void Game::useActiveCharacterItem(std::size_t index) {
    if (gameOver || activeCharacter == nullptr ||
        !activeCharacter->isAlive() || actedThisTurn) {
        throw std::logic_error("Item use is not available.");
    }

    activeCharacter->getInventory().useItem(
        index, *activeCharacter
    );

    markActed();
    endTurn();
}

void Game::transferActiveCharacterItem(
    std::size_t index, Character& recipient
) {
    if (gameOver || activeCharacter == nullptr ||
        !activeCharacter->isAlive() || actedThisTurn) {
        throw std::logic_error("Item transfer is not available.");
    }

    bool registered = false;

    for (const auto& member :
         getCurrentPlayer().getCharacters()) {
        if (member.get() == &recipient) {
            registered = true;
            break;
        }
    }

    if (!registered || &recipient == activeCharacter ||
        !recipient.isAlive() ||
        recipient.getOwnerId() != activeCharacter->getOwnerId()) {
        throw std::logic_error("Invalid item recipient.");
    }

    const Position from = activeCharacter->getPosition();
    const Position to = recipient.getPosition();

    int rowDifference = from.getRow() - to.getRow();
    int columnDifference = from.getColumn() - to.getColumn();

    if (rowDifference < 0) {
        rowDifference = -rowDifference;
    }

    if (columnDifference < 0) {
        columnDifference = -columnDifference;
    }

    if (rowDifference + columnDifference != 1) {
        throw std::logic_error("Recipient must be adjacent.");
    }

    activeCharacter->getInventory().transferItem(
        index, recipient.getInventory()
    );

    markActed();
    endTurn();
}

void Game::defendWithActiveCharacter() {
    if (gameOver || activeCharacter == nullptr ||
        !activeCharacter->isAlive() || actedThisTurn) {
        throw std::logic_error("Defend is not available.");
    }

    activeCharacter->defend();
    markActed();
    endTurn();
}

void Game::passTurn() {
    if (gameOver || activeCharacter == nullptr ||
        !activeCharacter->isAlive() || actedThisTurn) {
        throw std::logic_error("Pass is not available.");
    }

    endTurn();
}

void Game::markActed() {
    if (gameOver || activeCharacter == nullptr ||
        actedThisTurn) {
        throw std::logic_error("Action is not available.");
    }

    actedThisTurn = true;
}

void Game::endTurn() {
    if (gameOver) {
        return;
    }

    if (checkVictory()) {
        if (activeCharacter != nullptr) {
            activeCharacter->endTurn();
            activeCharacter = nullptr;
        }
        gameOver = true;
        movedThisTurn = false;
        actedThisTurn = false;
        return;
    }

    if (activeCharacter != nullptr) {
        activeCharacter->endTurn();
        activeCharacter = nullptr;
    }

    movedThisTurn = false;
    actedThisTurn = false;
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
